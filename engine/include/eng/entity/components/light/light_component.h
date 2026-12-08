#ifndef LIGHT_COMPONENT_H
#define LIGHT_COMPONENT_H

#include <glm.hpp>

namespace eng {
enum LightType : std::uint32_t {
  SPOT = 0,
  POINT = 1,
  DIRECTION = 2,
  COUNT = 3
};
namespace Light {
inline const char *ToString(LightType type) {
  switch (type) {
  case LightType::DIRECTION:
    return "Direction";
  case LightType::POINT:
    return "Point";
  case LightType::SPOT:
    return "Spot";
  default:
    return "None";
  }
}
} // namespace Light
struct LightComponent {
  LightType type = LightType::DIRECTION;

  glm::vec3 position{0.0f};
  glm::vec3 direction{0.0f, -1.0f, 0.0f};

  glm::vec3 ambient{0.2f};
  glm::vec3 diffuse{0.5f};
  glm::vec3 specular{1.0f};

  float constant{1.0f};
  float linear{0.09f};
  float quadratic{0.032f};

  float innerCutoff{glm::cos(glm::radians(12.5f))};
  float outerCutoff{glm::cos(glm::radians(17.5f))};
};
} // namespace eng

#endif // !DEBUG
