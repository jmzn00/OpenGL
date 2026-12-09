#ifndef CAMERA_COMPONENT_SERIALIZATION_H
#define CAMERA_COMPONENT_SERIALIZATION_H

#include "eng/entity/components/camera/camera_component.h"
#include <nlohmann/json.hpp>

namespace eng {
inline nlohmann::json EncodeCamera(const CameraComponent &camera) {
  return {{"fov", camera.GetFov()},
          {"near", camera.GetNear()},
          {"far", camera.GetFar()}};
}
inline CameraComponent DecodeCamera(const nlohmann::json block) {
  const float fov = block.at("fov").get<float>();
  const float near = block.at("near").get<float>();
  const float far = block.at("far").get<float>();

  return CameraComponent(fov, near, far);
}
} // namespace eng
#endif
