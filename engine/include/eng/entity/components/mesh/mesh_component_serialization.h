#ifndef MESH_COMPONENT_SERIALIZATION_H
#define MESH_COMPONENT_SERIALIZATION_H

#include "eng/asset/asset_manager.h"
#include "eng/entity/components/mesh/mesh_component.h"
#include "eng/entity/components/serialization_util.h"
#include "eng/graphics/material/material.h"

#include <memory>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

namespace eng {
inline nlohmann::json EncodeMesh(const MeshComponent &mesh) {
  return {{"mesh", mesh.mesh->GetKey()},
          {"material", util::SerializeMaterial(*mesh.material)}};
}
inline MeshComponent DecodeMesh(const nlohmann::json &block) {
  auto &meshes = AssetManager::Get().Meshes();
  auto &materials = AssetManager::Get().Materials();
  auto &shaders = AssetManager::Get().Shaders();
  auto &textureLibrary = AssetManager::Get().Textures();

  if (block.contains("mesh")) {
    auto mesh = meshes.Create(block.at("mesh").get<std::string>());
    if (!mesh) {
      throw std::runtime_error("DECODE_MESH: MESH NULL");
    }

    const nlohmann::json &materialJson = block.at("material");
    auto material =
        std::make_shared<Material>(*materials.GetMaterial("Default"));
    material->SetShaderProgram(
        shaders.GetShader(materialJson.at("shader").get<std::string>()));

    const int alphaMode = materialJson.at("alphamode").get<int>();
    if (alphaMode < static_cast<int>(AlphaMode::Opaque) ||
        alphaMode > static_cast<int>(AlphaMode::Blend)) {
      throw std::runtime_error("DECODE_MESH: ALPHA MODE INVALID");
    }
    material->SetAlphaMode(static_cast<AlphaMode>(alphaMode));

    const nlohmann::json &textures = materialJson.at("textures");
    const std::string diffuse = textures.at("diffuse").get<std::string>();
    const std::string specular = textures.at("specular").get<std::string>();
    const std::string emission = textures.at("emission").get<std::string>();
    const std::string reflection = textures.at("reflection").get<std::string>();

    if (!diffuse.empty()) {
      material->SetDiffuseTexture(textureLibrary.GetTexture(diffuse));
    }
    if (!specular.empty()) {
      material->SetSpecularMap(textureLibrary.GetTexture(specular));
    }
    if (!emission.empty()) {
      material->SetEmissionMap(textureLibrary.GetTexture(emission));
    }
    if (!reflection.empty()) {
      material->SetReflectionMap(textureLibrary.GetTexture(reflection));
    }

    for (auto it = materialJson.at("vec3Params").begin();
         it != materialJson.at("vec3Params").end(); ++it) {
      material->SetVec3(it.key(), util::ReadVec3(it.value()));
    }
    for (auto it = materialJson.at("floatParams").begin();
         it != materialJson.at("floatParams").end(); ++it) {
      material->SetFloat(it.key(), it.value().get<float>());
    }
    return MeshComponent{mesh, material};
  } else {
    throw std::runtime_error("DECODE_MESH: NO MESH BLOCK");
  }
}
} // namespace eng
#endif
