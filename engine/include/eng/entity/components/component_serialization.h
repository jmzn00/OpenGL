#ifndef COMPONENT_SERIALIZATION_H
#define COMPONENT_SERIALIZATION_H

#include "eng/entity/components/camera/camera_component_serialization.h"
#include "eng/entity/components/light/light_component_serialization.h"
#include "eng/entity/components/mesh/mesh_component_serialization.h"
#include "eng/entity/components/model/model_component_serialization.h"
#include "eng/entity/entity.h"
#include <nlohmann/json.hpp>
#include <stdexcept>
namespace eng {
class ComponentSerialization final {
public:
  void WriteComponents(const Entity &entity, nlohmann::json &entityJson) const {
    if (const auto *camera = entity.TryGetComponent<CameraComponent>()) {
      entityJson["camera"] = EncodeCamera(*camera);
    }
    if (const auto *light = entity.TryGetComponent<LightComponent>()) {
      entityJson["light"] = EncodeLight(*light);
    }
    if (const auto *mesh = entity.TryGetComponent<MeshComponent>()) {
      entityJson.update(EncodeMesh(*mesh));
    }
    if (const auto *model = entity.TryGetComponent<ModelComponent>()) {
      if (model->GetModel() == nullptr) {
        throw std::runtime_error("WRITE_COMPONENTS: MODEL NULL");
      }
      entityJson["model"] = EncodeModel(*model);
    }
  }
  void ReadComponents(Entity &entity, const nlohmann::json &entityJson) {
    if (const auto light = entityJson.find("light");
        light != entityJson.end()) {
      entity.AddComponent<LightComponent>(DecodeLight(*light));
    }
    if (entityJson.contains("mesh")) {
      entity.AddComponent<MeshComponent>(DecodeMesh(entityJson));
    }
    if (entityJson.contains("model")) {
      entity.AddComponent<ModelComponent>(DecodeModel(entityJson));
    }
    if (const auto camera = entityJson.find("camera");
        camera != entityJson.end()) {
      const auto decoded = DecodeCamera(*camera);
      entity.AddComponent<CameraComponent>(decoded.GetFov(), decoded.GetNear(),
                                           decoded.GetFar());
    }
  }

private:
};
} // namespace eng
#endif
