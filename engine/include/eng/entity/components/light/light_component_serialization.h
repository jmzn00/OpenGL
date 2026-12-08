#ifndef LIGHT_COMPONENT_SERIALIZATION_H
#define LIGHT_COMPONENT_SERIALIZATION_H

#include "eng/entity/components/light/light_component.h"
#include "eng/entity/components/serialization_util.h"
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace eng {
inline nlohmann::json EncodeLight(const LightComponent &light) {
  return {{"type", static_cast<int>(light.type)},
          {"diffuse", util::WriteVec3(light.diffuse)},
          {"specular", util::WriteVec3(light.specular)},
          {"ambient", util::WriteVec3(light.ambient)},
          {"position", util::WriteVec3(light.position)},
          {"direction", util::WriteVec3(light.direction)},
          {"constant", light.constant},
          {"linear", light.linear},
          {"quadratic", light.quadratic},
          {"innerCutoff", light.innerCutoff},
          {"outerCutoff", light.outerCutoff}};
}
inline LightComponent DecodeLight(const nlohmann::json block) {

  const auto &type = block.at("type");
  if (!type.is_number_integer() || (type < 0 || type > 2)) {
    throw std::runtime_error("light.type is invalid");
  }

  LightComponent light;
  light.type = static_cast<LightType>(type.get<int>());
  light.ambient = util::ReadVec3(block.at("ambient"));
  light.diffuse = util::ReadVec3(block.at("diffuse"));
  light.specular = util::ReadVec3(block.at("specular"));
  light.position = util::ReadVec3(block.at("position"));
  light.direction = util::ReadVec3(block.at("direction"));
  light.linear = block.at("linear").get<float>();
  light.quadratic = block.at("quadratic").get<float>();
  light.constant = block.at("constant").get<float>();
  light.innerCutoff = block.at("innerCutoff").get<float>();
  light.outerCutoff = block.at("outerCutoff").get<float>();

  return light;
}
} // namespace eng
#endif // !LIGHT_COMPONENT_SERIALIZATION
