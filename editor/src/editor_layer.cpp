#include "editor_layer.h"

#include "editor_context.h"
#include "eng/entity/components.h"
#include "eng/entity/components/camera/camera_component.h"
#include "imgui_internal.h"
#include "panels/console/console.h"
#include "panels/game/game_panel.h"
#include "panels/inspector/inspector.h"
#include "panels/post_process/post_process_panel.h"
#include "panels/profiler/profiler_panel.h"
#include "panels/properties/properties_panel.h"
#include "panels/toolbar/toolbar.h"
#include "panels/viewport/viewport_panel.h"
#include <eng/asset/asset_manager.h>
#include <eng/physics/physics_simulation.h>
#include <memory>

namespace eng {
EditorLayer::EditorLayer(EngineContext &ctx, EditorContext &editorContext)
    : Layer("EditorLayer"), m_editorContext{editorContext},
      m_engineContext{ctx} {
  ctx.GetLogger().Info("[EditorLayer] Initialized");
}
void EditorLayer::OnAttach() {
  CommandExecutor &commandExecutor = m_editorContext.GetCommandExecutor();
  Scene &currentScene = m_editorContext.GetCurrentScene();

  ComponentPropertiesDrawers drawers{m_editorContext};
  RegisterComponentEditors(drawers);

  m_sceneSerializer = std::make_unique<SceneSerializer>(currentScene);

  m_components.push_back(std::make_unique<Console>(commandExecutor));
  m_components.push_back(std::make_unique<Inspector>(
      currentScene, m_editorContext, commandExecutor));
  m_components.push_back(std::make_unique<PropertiesPanel>(
      currentScene, m_editorContext, m_componentRegistry));
  m_components.push_back(std::make_unique<Toolbar>(
      commandExecutor, *m_sceneSerializer, currentScene, m_editorContext));
  m_components.push_back(std::make_unique<ProfilerPanel>());
  m_components.push_back(std::make_unique<ViewportPanel>(
      currentScene, m_editorContext.GetSceneViewport()));

  m_components.push_back(std::make_unique<GamePanel>(
      currentScene, m_editorContext.GetGameViewport()));

  m_components.push_back(std::make_unique<PostProcessPanel>(commandExecutor));

  for (auto &component : m_components) {
    if (!component->Init(m_engineContext)) {
      m_engineContext.GetLogger().Error("[Editor] Component failed to init");
    }
  }
}
void EditorLayer::RegisterComponentEditors(
    ComponentPropertiesDrawers &drawers) {
  ComponentEditor transform;
  transform.id = "engine.transform";
  transform.label = "Transform";
  transform.has = [](const Entity &) { return true; };

  transform.draw = [this, drawers](Entity &entity, EditorContext &ctx) mutable {
    if (drawers.DrawTransform(entity.Transform())) {
      m_transformEditEntityId = entity.GetID();
      ctx.GetCurrentScene().GetPhysics().BeginTransformEdit(entity.GetID());
    }
  };
  m_componentRegistry.Register(std::move(transform));

  m_componentRegistry.Register<ModelComponent>(
      "engine.model", "Model",
      [](Entity &entity) { entity.AddComponent<ModelComponent>(); },
      [drawers](ModelComponent &component, EditorContext &) mutable {
        drawers.DrawModel(component);
      });
  m_componentRegistry.Register<LightComponent>(
      "engine.light", "Light",
      [](Entity &entity) { entity.AddComponent<LightComponent>(); },
      [drawers](LightComponent &component, EditorContext &) mutable {
        drawers.DrawLight(component);
      });
  m_componentRegistry.Register<PhysicsBodyComponent>(
      "engine.physics_body", "Physics Body",
      [](Entity &entity) { entity.AddComponent<PhysicsBodyComponent>(); },
      [drawers](PhysicsBodyComponent &component, EditorContext &) mutable {
        drawers.DrawPhysicsBody(component);
      });
  m_componentRegistry.Register<CameraComponent>(
      "engine.camera", "Camera",
      [](Entity &entity) { entity.AddComponent<CameraComponent>(); },
      [drawers](CameraComponent &component, EditorContext &) mutable {
        drawers.DrawCamera(component);
      });
}
void EditorLayer::OnDetach() {
  for (auto &component : m_components) {
    component->Destroy();
  }
  m_components.clear();
  m_sceneSerializer.reset();
}
void EditorLayer::Update(float dt) {
  for (auto &component : m_components) {
    component->Update(dt);
  }
}
void EditorLayer::BuildDefaultDockLayout(ImGuiID dockspaceId,
                                         const ImVec2 &dockspaceSize) {
  ImGui::DockBuilderRemoveNode(dockspaceId);

  ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
  ImGui::DockBuilderSetNodeSize(dockspaceId, dockspaceSize);

  ImGuiID mainNode = dockspaceId;
  ImGuiID leftNode = 0;
  ImGuiID rightNode = 0;
  ImGuiID bottomNode = 0;

  ImGuiID rightTopNode = 0;
  ImGuiID rightBottomNode = 0;

  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Left, 0.20f, &leftNode,
                              &mainNode);
  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Right, 0.25f, &rightNode,
                              &mainNode);
  ImGui::DockBuilderSplitNode(rightNode, ImGuiDir_Down, 0.5f, &rightBottomNode,
                              &rightTopNode);
  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Down, 0.25f, &bottomNode,
                              &mainNode);

  ImGui::DockBuilderDockWindow("Inspector", leftNode);
  ImGui::DockBuilderDockWindow("Properties", rightTopNode);
  ImGui::DockBuilderDockWindow("Profiler", rightBottomNode);
  ImGui::DockBuilderDockWindow("Console", bottomNode);
  ImGui::DockBuilderDockWindow("Viewport", mainNode);
  ImGui::DockBuilderDockWindow("Game", bottomNode);
  ImGui::DockBuilderDockWindow("PostProcess", rightTopNode);

  ImGui::DockBuilderFinish(dockspaceId);
}
void EditorLayer::OnImGuiRender() {
  ImGuiViewport *viewport = ImGui::GetMainViewport();
  const float toolbarHeight = 48.0f;

  ImGui::SetNextWindowPos(
      ImVec2(viewport->Pos.x, viewport->Pos.y + toolbarHeight));
  ImGui::SetNextWindowSize(
      ImVec2(viewport->Size.x, viewport->Size.y - toolbarHeight));
  ImGui::SetNextWindowViewport(viewport->ID);

  ImGuiWindowFlags hostFlags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
      ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
      ImGuiWindowFlags_NoDocking;

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

  ImGui::Begin("EditorDockspaceHost", nullptr, hostFlags);

  ImGui::PopStyleVar(2);

  ImGuiID dockspaceId = ImGui::GetID("EditorDockspace");
  ImVec2 dockspaceSize = ImGui::GetContentRegionAvail();

  ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f));

  if (!m_dockLayoutBuilt) {
    BuildDefaultDockLayout(dockspaceId, dockspaceSize);
    m_dockLayoutBuilt = true;
  }

  ImGui::End();

  const auto previousEdit = m_transformEditEntityId;
  m_transformEditEntityId.reset();
  for (auto &component : m_components) {
    component->Draw();
  }

  if (previousEdit && previousEdit != m_transformEditEntityId) {
    auto &scene = m_editorContext.GetCurrentScene();
    if (auto *entity = scene.FindEntityById(*previousEdit)) {
      scene.GetPhysics().EndTransformEdit(*previousEdit, entity->Transform());
    }
  }
}
} // namespace eng
