#include <eng/asset/asset_manager.h>
#include <eng/camera/camera.h>
#include <eng/core/logger.h>
#include <eng/entity/components.h>
#include <eng/graphics/material/material.h>
#include <eng/renderer/model.h>
#include <eng/scene/scene.h>
#include <eng/scene/scene_serializer.h>

#include <cstdint>
#include <fstream>
#include <optional>
#include <unordered_map>
#include <unordered_set>

namespace {
glm::vec3 ReadVec3(const nlohmann::json &value) {
  if (!value.is_array() || value.size() != 3)
    throw std::runtime_error("Expected a vec3 array");
  return {value.at(0).get<float>(), value.at(1).get<float>(),
          value.at(2).get<float>()};
}

void ReadTransformVec3(const nlohmann::json &transform, const char *name,
                       glm::vec3 &output) {
  output = ReadVec3(transform.at(name));
}
} // namespace

namespace eng {
SceneSerializer::SceneSerializer(Scene &scene) : m_scene{scene} {}

bool SceneSerializer::Save(const std::filesystem::path &path,
                           Camera &editorCamera) const {
  using nlohmann::json;
  std::error_code filesystemError;
  if (!path.parent_path().empty())
    std::filesystem::create_directories(path.parent_path(), filesystemError);
  if (filesystemError)
    return false;

  json root;
  root["version"] = 2;
  root["sceneName"] = m_scene.GetName();

  glm::vec3 camPos = editorCamera.GetPosition();

  root["editorCamera"] = {{"position", {camPos.x, camPos.y, camPos.z}},
                          {"pitch", editorCamera.Pitch},
                          {"yaw", editorCamera.Yaw}};

  root["entities"] = json::array();
  for (const auto &entityPtr : m_scene.GetEntities()) {
    const Entity &entity = *entityPtr;

    json entityJson;
    entityJson["id"] = entity.GetID();
    entityJson["parent"] =
        entity.GetParent() ? json(*entity.GetParent()) : json(nullptr);

    const TransformComponent &transform = entity.Transform();
    glm::vec3 position = transform.GetPosition();
    glm::vec3 rotaion = transform.GetRotation();
    glm::vec3 scale = transform.GetScale();

    entityJson["name"] = entity.GetName();
    entityJson["transform"] = {
        {"translation", {position.x, position.y, position.z}},
        {"rotation", {rotaion.x, rotaion.y, rotaion.z}},
        {"scale", {scale.x, scale.y, scale.z}}};

    m_componentSerialization.WriteComponents(entity, entityJson);
    /*
        } else if (entity.HasComponent<ModelComponent>()) {
      ModelComponent &model = entity.GetComponent<ModelComponent>();
      entityJson["model"] = model.GetModel()->GetKey();
    }
    */
    root["entities"].push_back(entityJson);
  }

  std::ofstream file(path);
  if (!file)
    return false;

  file << root.dump(4);
  return file.good();
}
bool SceneSerializer::Load(const std::filesystem::path &path,
                           Camera &editorCamera) {
  using nlohmann::json;
  Logger &log = Logger::Instance();
  ShaderLibrary &shaders = AssetManager::Get().Shaders();
  TextureLibrary &textureLibrary = AssetManager::Get().Textures();
  MeshLibrary &meshes = AssetManager::Get().Meshes();
  MaterialLibrary &materials = AssetManager::Get().Materials();
  ModelLibrary &models = AssetManager::Get().Models();

  try {
    std::ifstream file(path);
    if (!file) {
      log.Error("[SCENE SERIALIZER] FILE OPEN FAILED");
      return false;
    }

    json root;
    file >> root;
    const int version = root.at("version").get<int>();
    if ((version != 1 && version != 2) || !root.at("entities").is_array()) {
      log.Error("[SCENE SERIALIZER] ROOT FAILED");
      return false;
    }

    if (root.contains("editorCamera") && !root.at("editorCamera").is_null()) {
      const auto &data = root.at("editorCamera");

      const glm::vec3 position = ReadVec3(data.at("position"));
      const float pitch = data.at("pitch").get<float>();
      const float yaw = data.at("yaw").get<float>();

      Camera &camera = editorCamera;
      camera.Pitch = pitch;
      camera.Yaw = yaw;
      camera.MoveTo(position);
      camera.Look(pitch, yaw);
    }

    std::vector<std::unique_ptr<Entity>> loadedEntities;
    loadedEntities.reserve(root.at("entities").size());
    std::unordered_map<std::uint32_t, Entity *> savedEntities;
    std::unordered_map<std::uint32_t, std::optional<std::uint32_t>> parents;
    auto readId = [](const json &value) -> std::uint32_t {
      if (!value.is_number_integer() || value.get<std::int64_t>() < 0 ||
          value.get<std::uint64_t>() > UINT32_MAX)
        throw std::runtime_error("Invalid entity ID");
      return value.get<std::uint32_t>();
    };

    for (const json &entityJson : root.at("entities")) {
      auto entity =
          std::make_unique<Entity>(entityJson.at("name").get<std::string>());
      if (version == 2) {
        const auto savedId = readId(entityJson.at("id"));
        if (!savedEntities.emplace(savedId, entity.get()).second)
          throw std::runtime_error("Duplicate entity ID");
        const auto &parent = entityJson.at("parent");
        parents.emplace(savedId,
                        parent.is_null()
                            ? std::nullopt
                            : std::optional<std::uint32_t>(readId(parent)));
      }
      const json &transformJson = entityJson.at("transform");

      TransformComponent &transform = entity->Transform();
      glm::vec3 position = transform.GetPosition();
      glm::vec3 rotaion = transform.GetRotation();
      glm::vec3 scale = transform.GetScale();

      ReadTransformVec3(transformJson, "translation", position);
      ReadTransformVec3(transformJson, "rotation", rotaion);
      ReadTransformVec3(transformJson, "scale", scale);

      transform.SetPosition(position);
      transform.SetRotation(rotaion);
      transform.SetScale(scale);

      m_componentSerialization.ReadComponents(*entity, entityJson);
      /*
         else if (entityJson.contains("model")) {
          const std::string assetPath =
        entityJson.at("model").get<std::string>();
          entity->AddComponent<ModelComponent>().SetModel(
              models.LoadModel(assetPath));
        }
      */
      loadedEntities.push_back(std::move(entity));
    }

    std::unordered_set<std::uint32_t> validated;
    for (const auto &[savedId, parentId] : parents) {
      std::unordered_set<std::uint32_t> chain;
      std::optional<std::uint32_t> current = savedId;
      while (current && !validated.count(*current)) {
        if (!chain.insert(*current).second)
          throw std::runtime_error("Cycle in entity hierarchy");
        const auto it = parents.find(*current);
        if (it == parents.end())
          throw std::runtime_error("Missing parent entity");
        current = it->second;
      }
      validated.insert(chain.begin(), chain.end());
    }

    if (version == 2) {
      for (const json &entityJson : root.at("entities")) {
        const auto savedId = readId(entityJson.at("id"));
        if (const auto parentId = parents.at(savedId)) {
          Entity *child = savedEntities.at(savedId);
          Entity *parent = savedEntities.at(*parentId);
          child->SetParent(parent->GetID());
          parent->AddChild(child->GetID());
        }
      }
    }

    const auto sceneName = root.at("sceneName").get<std::string>();
    m_scene.ReplaceEntities(std::move(loadedEntities));

    std::string msg{"[SCENE SERIALIZER] LOADED "};
    msg += sceneName;

    log.Info(msg);
    return true;
  } catch (const std::exception &e) {
    std::string msg{"[SCENE SERIALZIER] LOAD FAILED: "};
    msg += e.what();
    log.Error(msg);
    return false;
  }
}
} // namespace eng
