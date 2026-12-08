#ifndef SERIALIZATION_UTIL_H
#define SERIALIZATION_UTIL_H

#include <glm.hpp>
#include <nlohmann/json.hpp>

#include "eng/graphics/material/material.h"

namespace eng {
namespace util {
inline nlohmann::json WriteVec3(const glm::vec3 &vec) {
  return nlohmann::json::array({vec.x, vec.y, vec.z});
}
inline glm::vec3 ReadVec3(const nlohmann::json &value) {
  if (!value.is_array() || value.size() != 3) {
    throw std::runtime_error("READ_VEC3: INVALID JSON BLOCK");
  }
  return {value.at(0).get<float>(), value.at(1).get<float>(),
          value.at(2).get<float>()};
}
inline nlohmann::json SerializeMaterial(const Material &material) {
  using nlohmann::json;

  json root;

  root["shader"] = material.GetShaderProgram().GetKey();
  root["alphamode"] = static_cast<int>(material.GetAlphaMode());

  root["textures"] = {{"diffuse", material.GetDiffuseTextureKey()},
                      {"specular", material.GetSpecularTextureKey()},
                      {"emission", material.GetEmissionTextureKey()},
                      {"reflection", material.GetReflectionTextureKey()}};
  root["vec3Params"] = json::object();
  for (const auto &[name, value] : material.GetVec3Params())
    root["vec3Params"][name] = {value.x, value.y, value.z};
  root["floatParams"] = json::object();
  for (const auto &[name, value] : material.GetFloatParams())
    root["floatParams"][name] = value;

  return root;
}

} // namespace util

} // namespace eng
#endif
