#ifndef COMPONENT_PROPERTIES_DRAWERS_H
#define COMPONENT_PROPERTIES_DRAWERS_H

#include "editor_context.h"
#include "eng/entity/components/camera/camera_component.h"
#include <eng/asset/asset_manager.h>
#include <eng/entity/components.h>
#include <imgui.h>

namespace eng {
class ComponentPropertiesDrawers {
public:
  explicit ComponentPropertiesDrawers(EditorContext &context)
      : m_editorContext{context} {}
  void DrawPhysicsBody(PhysicsBodyComponent &physics) {
    using BodyType = PhysicsBodyComponent::PhsycisBodyType;

    int type = physics.type == BodyType::DYNAMIC ? 1 : 0;
    const char *types[] = {"Static", "Dynamic"};
    if (ImGui::Combo("Body Type", &type, types, IM_ARRAYSIZE(types))) {
      physics.type = type == 1 ? BodyType::DYNAMIC : BodyType::STATIC;
    }

    glm::vec3 size = physics.boxHalfExtents * 2.0f;
    if (ImGui::DragFloat3("BoxSize", &size.x, 0.05f, 0.02f, 0.0f, "%.2f",
                          ImGuiSliderFlags_AlwaysClamp)) {
      physics.boxHalfExtents = size * 0.5f;
    }
    if (physics.type == BodyType::DYNAMIC) {
      ImGui::DragFloat("Density", &physics.density, 0.05f, 0.01f, 0.0f, "%.2f",
                       ImGuiSliderFlags_AlwaysClamp);
    }

    ImGui::DragFloat("Friction", &physics.friction, 0.01f, 0.0f, 1.0f, "%.2f",
                     ImGuiSliderFlags_AlwaysClamp);
  }
  void DrawCamera(CameraComponent &camera) {
    float fov = camera.GetFov();
    float near = camera.GetNear();
    float far = camera.GetFar();

    if (ImGui::DragFloat("Fov", &fov)) {
      camera.SetFov(fov);
    }
    if (ImGui::DragFloat("Near", &near)) {
      camera.SetNear(near);
    }
    if (ImGui::DragFloat("Far", &far)) {
      camera.SetFar(far);
    }
  }
  // returns if the position control is active
  bool DrawTransform(TransformComponent &transform) {
    glm::vec3 position = transform.GetPosition();
    glm::vec3 rotation = transform.GetRotation();
    glm::vec3 scale = transform.GetScale();

    const bool changed = ImGui::DragFloat3("Position", &position.x, 0.1f);
    const bool positionActive = ImGui::IsItemActive();

    if (changed) {
      transform.SetPosition(position);
    }
    if (ImGui::DragFloat3("Rotation", &rotation.x, 0.1f)) {
      transform.SetRotation(rotation);
    }
    if (ImGui::DragFloat3("Scale", &scale.x, 0.1f)) {
      transform.SetScale(scale);
    }

    return positionActive;
  }
  void DrawModel(ModelComponent &component) {
    auto &assets = AssetManager::Get();
    auto &models = assets.Models().Assets();

    const char *preview =
        component.GetModel() ? component.GetModel()->GetKey().c_str() : "None";

    if (ImGui::BeginCombo("Model", preview)) {
      for (const auto &asset : models) {
        ImGui::PushID(asset.relativePath.c_str());

        if (ImGui::Selectable(asset.name.c_str())) {
          component.SetModel(assets.Models().LoadModel(asset.relativePath));
        }
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
  }
  void DrawLight(LightComponent &light) {
    if (ImGui::BeginCombo("Type", Light::ToString(light.type))) {
      for (int i = 0; i < static_cast<int>(LightType::COUNT); ++i) {
        const auto type = static_cast<LightType>(i);
        const bool selected = light.type == type;
        if (ImGui::Selectable(Light::ToString(type), selected))
          light.type = type;
        if (selected)
          ImGui::SetItemDefaultFocus();
      }
      ImGui::EndCombo();
    }

    ImGui::ColorEdit3("Ambient", &light.ambient.x);
    ImGui::ColorEdit3("Diffuse", &light.diffuse.x);
    ImGui::ColorEdit3("Specular", &light.specular.x);

    if (light.type != LightType::DIRECTION) {
      ImGui::SeparatorText("Attenuation");
      ImGui::DragFloat("Constant", &light.constant, 0.01f, 0.001f, 100.0f,
                       "%.3f", ImGuiSliderFlags_AlwaysClamp);
      ImGui::DragFloat("Linear", &light.linear, 0.001f, 0.0f, 100.0f, "%.3f",
                       ImGuiSliderFlags_AlwaysClamp);
      ImGui::DragFloat("Quadratic", &light.quadratic, 0.001f, 0.0f, 100.0f,
                       "%.3f", ImGuiSliderFlags_AlwaysClamp);
    }

    if (light.type == LightType::SPOT) {
      float inner =
          glm::degrees(glm::acos(glm::clamp(light.innerCutoff, -1.0f, 1.0f)));
      float outer =
          glm::degrees(glm::acos(glm::clamp(light.outerCutoff, -1.0f, 1.0f)));
      ImGui::SeparatorText("Spot Cone");
      if (ImGui::SliderFloat("Inner Angle", &inner, 0.0f,
                             glm::max(0.0f, outer - 0.1f), "%.1f deg",
                             ImGuiSliderFlags_AlwaysClamp))
        light.innerCutoff = glm::cos(glm::radians(inner));
      if (ImGui::SliderFloat("Outer Angle", &outer, inner + 0.1f, 89.9f,
                             "%.1f deg", ImGuiSliderFlags_AlwaysClamp))
        light.outerCutoff = glm::cos(glm::radians(outer));
    }
  }

private:
  EditorContext &m_editorContext;
};
} // namespace eng
#endif // COMPONENT_PROPERTIES_DRAWERS_H
