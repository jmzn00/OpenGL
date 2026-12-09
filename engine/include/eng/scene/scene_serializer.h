#ifndef SCENE_SERIALIZER_H
#define SCENE_SERIALIZER_H

#include "eng/entity/components/component_serialization.h"
#include <filesystem>
#include <nlohmann/json.hpp>
namespace eng {
class Scene;
class Camera;

class SceneSerializer {
public:
  explicit SceneSerializer(Scene &scene);

  bool Save(const std::filesystem::path &path, Camera &editorCamera) const;
  bool Load(const std::filesystem::path &path, Camera &editorCamera);

private:
  Scene &m_scene;
  ComponentSerialization m_componentSerialization{};
};
} // namespace eng

#endif // !SCENE_SERIALIZER_H
