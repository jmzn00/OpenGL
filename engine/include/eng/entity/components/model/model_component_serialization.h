#ifndef MODEL_COMPONENT_SERIALIZATION_H
#define MODEL_COMPONENT_SERIALIZATION_H

#include "eng/asset/asset_manager.h"
#include "eng/entity/components/model/model_component.h"
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

namespace eng {
inline nlohmann::json EncodeModel(const ModelComponent &model) {
  return model.GetModel()->GetKey();
}
inline ModelComponent DecodeModel(const nlohmann::json &block) {

  auto &modelLibrary = AssetManager::Get().Models();
  if (!block.contains("model")) {
    throw std::runtime_error("MODEL_DECODE: NO MODEL IN BLOCK");
  }

  ModelComponent model{};
  model.SetModel(modelLibrary.LoadModel(block.at("model").get<std::string>()));

  return model;
}
} // namespace eng
#endif
