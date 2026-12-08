#include "eng/physics/physics_simulation.h"
#include "box3d/box3d.h"
#include "box3d/collision.h"
#include "box3d/id.h"
#include "box3d/types.h"
#include "eng/profiler/profiler.h"
#include "eng/time/stopwatch.h"
#include <detail/type_vec.hpp>
#include <gtc/quaternion.hpp>

#include <algorithm>
#include <eng/entity/entity.h>
#include <eng/scene/scene.h>
#include <unordered_set>

namespace eng {
namespace {
void ApplyBodyTransform(b3BodyId bodyId, const TransformComponent &transform) {
  const auto position = transform.GetPosition();
  const glm::quat rotation(transform.GetRotation());
  b3Body_SetTransform(bodyId, {position.x, position.y, position.z},
                      {{rotation.x, rotation.y, rotation.z}, rotation.w});
}
} // namespace

PhysicsSimulation::~PhysicsSimulation() { Stop(); }
bool PhysicsSimulation::Start() {
  if (b3World_IsValid(m_physicsWorld)) {
    return false;
  }
  b3WorldDef worldDef = b3DefaultWorldDef();
  worldDef.gravity = {0.0f, -9.81f, 0.0f};
  m_physicsWorld = b3CreateWorld(&worldDef);
  if (!b3World_IsValid(m_physicsWorld)) {
    return false;
  }
  return true;
}
void PhysicsSimulation::Stop() {
  if (b3World_IsValid(m_physicsWorld)) {
    b3DestroyWorld(m_physicsWorld);
  }
  m_physicsWorld = b3_nullWorldId;
  m_bodies.clear();
  m_physicsAccumulator = 0.0f;
}
void PhysicsSimulation::Update(float dt, Scene &scene) {

  Stopwatch sw{};
  constexpr float physicsStep = 1.0f / 60.0f;
  constexpr float maxCatchUpTime = 4 * physicsStep;

  if (!b3World_IsValid(m_physicsWorld)) {
    return;
  }
  SynchronizeBodies(scene);
  // Drop excess time after a stall so physics can't monopolize the next frame.
  m_physicsAccumulator =
      std::clamp(m_physicsAccumulator + dt, 0.0f, maxCatchUpTime);

  while (m_physicsAccumulator >= physicsStep) {
    b3World_Step(m_physicsWorld, physicsStep, 4);
    m_physicsAccumulator -= physicsStep;
  }
  for (auto &body : m_bodies) {
    if (body.second.beingEdited) {
      continue;
    }
    auto *entity = scene.FindEntityById(body.first);
    if (!entity) {
      continue;
    }

    auto pos = b3Body_GetPosition(body.second.bodyId);
    auto rot = b3Body_GetRotation(body.second.bodyId);

    const glm::quat orientation{rot.s, rot.v.x, rot.v.y, rot.v.z};

    auto &transform = entity->Transform();
    transform.SetPosition({pos.x, pos.y, pos.z});
    transform.SetRotation(glm::eulerAngles(orientation));
  }
  Profiler::Get().SetPhysicsMs(sw.ElapsedMs());
}

void PhysicsSimulation::SynchronizeBodies(Scene &scene) {
  if (!b3World_IsValid(m_physicsWorld)) {
    return;
  }

  std::unordered_set<std::uint32_t> activeEntityIds;

  for (const auto &entity : scene.GetEntities()) {
    const auto *physics = entity->TryGetComponent<PhysicsBodyComponent>();
    if (!physics || entity->GetParent()) {
      continue;
    }

    const auto entityId = entity->GetID();
    activeEntityIds.insert(entityId);

    if (auto existing = m_bodies.find(entityId); existing != m_bodies.end()) {
      auto &body = existing->second;
      if (body.beingEdited) {
        ApplyBodyTransform(body.bodyId, entity->Transform());
      } else if (body.settings.type != physics->type) {
        const bool dynamic =
            physics->type == PhysicsBodyComponent::PhsycisBodyType::DYNAMIC;
        b3Body_SetType(body.bodyId, dynamic ? b3_dynamicBody : b3_staticBody);
        body.settings.type = physics->type;
      }
      continue;
    }

    const b3BodyId bodyId = CreateBody(*entity, *physics);
    if (b3Body_IsValid(bodyId)) {
      m_bodies.emplace(entityId, RuntimeBody{bodyId, *physics});
    }
  }

  for (auto it = m_bodies.begin(); it != m_bodies.end();) {
    if (activeEntityIds.contains(it->first)) {
      ++it;
      continue;
    }
    b3DestroyBody(it->second.bodyId);
    it = m_bodies.erase(it);
  }
}
void PhysicsSimulation::BeginTransformEdit(std::uint32_t entityId) {
  auto it = m_bodies.find(entityId);
  if (it == m_bodies.end()) {
    return;
  }

  auto &body = it->second;
  if (body.beingEdited || b3Body_GetType(body.bodyId) != b3_dynamicBody) {
    return;
  }

  b3Body_SetType(body.bodyId, b3_kinematicBody);
  b3Body_SetLinearVelocity(body.bodyId, {0.0f, 0.0f, 0.0f});
  b3Body_SetAngularVelocity(body.bodyId, {0.0f, 0.0f, 0.0f});
  body.beingEdited = true;
}
void PhysicsSimulation::EndTransformEdit(std::uint32_t entityId,
                                         const TransformComponent &transform) {
  auto it = m_bodies.find(entityId);
  if (it == m_bodies.end() || !it->second.beingEdited) {
    return;
  }

  auto &body = it->second;
  ApplyBodyTransform(body.bodyId, transform);

  b3Body_SetType(body.bodyId, b3_dynamicBody);
  b3Body_SetAwake(body.bodyId, true);
  body.beingEdited = false;
}
const b3BodyId PhysicsSimulation::CreateBody(Entity &entity,
                                             PhysicsBodyComponent component) {
  const auto &transform = entity.Transform();
  const glm::vec3 position = transform.GetPosition();
  const glm::quat rotation(transform.GetRotation());
  const bool dynamic =
      component.type == PhysicsBodyComponent::PhsycisBodyType::DYNAMIC ? true
                                                                       : false;

  b3BodyDef bodyDef = b3DefaultBodyDef();
  bodyDef.type = dynamic ? b3_dynamicBody : b3_staticBody;
  bodyDef.position = {position.x, position.y, position.z};
  bodyDef.rotation = {{rotation.x, rotation.y, rotation.z}, rotation.w};
  const b3BodyId body = b3CreateBody(m_physicsWorld, &bodyDef);

  const glm::vec3 half = component.boxHalfExtents;
  const b3BoxHull box = b3MakeBoxHull(half.x, half.y, half.z);
  b3ShapeDef shapeDef = b3DefaultShapeDef();
  shapeDef.density = component.density;
  shapeDef.baseMaterial.friction = component.friction;
  b3CreateHullShape(body, &shapeDef, &box.base);

  return body;
}
} // namespace eng
