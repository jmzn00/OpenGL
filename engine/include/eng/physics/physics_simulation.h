#ifndef PHYSICS_SIMULATION
#define PHYSICS_SIMULATION

#include "box3d/id.h"
#include "eng/entity/components/physics_body/physics_body_component.h"
#include "eng/entity/components/transform/transform_component.h"
#include <box3d/box3d.h>
#include <eng/core/logger.h>

#include <cstdint>
#include <unordered_map>
namespace eng {
class Scene;
class Entity;
class PhysicsSimulation final {
public:
  PhysicsSimulation() = default;
  ~PhysicsSimulation();
  PhysicsSimulation(const PhysicsSimulation &) = delete;
  PhysicsSimulation &operator=(const PhysicsSimulation &) = delete;

  void SynchronizeBodies(Scene &scene);
  const b3BodyId CreateBody(Entity &entity, PhysicsBodyComponent component);
  bool Start();
  void Stop();
  void Update(float dt, Scene &scene);

  void BeginTransformEdit(std::uint32_t entityId);
  void EndTransformEdit(std::uint32_t entityId,
                        const TransformComponent &transform);

private:
  struct RuntimeBody {
    b3BodyId bodyId;
    PhysicsBodyComponent settings;
    bool beingEdited = false;
  };
  b3WorldId m_physicsWorld = b3_nullWorldId;
  float m_physicsAccumulator = 0.0f;

  std::unordered_map<std::uint32_t, RuntimeBody> m_bodies;
};
} // namespace eng
#endif
