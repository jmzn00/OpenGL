#ifndef SCENE_H
#define SCENE_H
#include <eng/core/engine_context.h>
#include <eng/entity/components.h>
#include <eng/entity/entity.h>
#include <eng/graphics/framebuffer.h>
#include <eng/physics/physics_simulation.h>
#include <eng/renderer/render_camera.h>
#include <eng/renderer/render_queue.h>
#include <eng/scene/scene_environment.h>

#include <memory>
#include <string>
#include <vector>

namespace eng {
struct LightRenderable {
  Entity *entity;
  LightComponent *light;
};
struct ModelRenderable {
  Entity *entity;
  ModelComponent *model;
};
struct MeshRenderable {
  Entity *entity;
  MeshComponent *mesh;
};
class Scene {
public:
  Scene(EngineContext &ctx, const std::string &name);
  Scene(const Scene &) = delete;
  Scene &operator=(const Scene &) = delete;

  void Update(float dt);
  void StartSimulation();
  void StopSimulation();
  void Render(const RenderCamera &camera, Framebuffer &scene,
              Framebuffer &output);

  Entity &CreateEntity();
  Entity &CreateEntity(const std::string &name);
  void ReplaceEntities(std::vector<std::unique_ptr<Entity>> entities);
  void ClearEntities();

  Entity *FindEntityByName(const std::string_view name) const;
  Entity *FindEntityById(const std::uint32_t id) const;

  bool SetParent(std::uint32_t childId, std::optional<std::uint32_t> parentId);
  glm::mat4 GetWorldTransform(const Entity &entity) const;

  SceneEnvironment &GetEnvironment() { return m_environment; }
  const std::string &GetName() const { return m_name; }
  void SetName(const std::string &name) { m_name = name; }
  void MarkRenderablesDirty() { m_renderablesDirty = true; }
  void BuildRenderableLists();

  const std::vector<std::unique_ptr<Entity>> &GetEntities() const;

  PhysicsSimulation &GetPhysics() { return m_physics; }

  const Entity *GetMainCamera() const {
    for (const auto &entity : m_entities) {
      if (entity->HasComponent<CameraComponent>()) {
        return entity.get();
      }
    }
    return nullptr;
  }

private:
  PhysicsSimulation m_physics{};

  SceneEnvironment m_environment{};
  std::vector<std::unique_ptr<Entity>> m_entities{};
  RenderQueue m_renderQueue{};
  EngineContext &m_engineContext;
  std::string m_name;

  std::vector<LightRenderable> m_lightRenderables;
  std::vector<ModelRenderable> m_modelRenderables;
  std::vector<MeshRenderable> m_meshRenderables;
  bool m_renderablesDirty = false;
};
} // namespace eng
#endif // !SCENE_H
