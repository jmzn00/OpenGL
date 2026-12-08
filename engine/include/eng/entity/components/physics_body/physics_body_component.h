#ifndef PHYSICS_BODY_COMPONENT_H
#define PHYSICS_BODY_COMPONENT_H

#include <glm.hpp>

namespace eng {
struct PhysicsBodyComponent {
  enum PhsycisBodyType { STATIC, DYNAMIC };
  PhsycisBodyType type = PhsycisBodyType::STATIC;
  glm::vec3 boxHalfExtents{0.5f, 0.5f, 0.5f};
  float density = 1.0f;
  float friction = 0.3f;
};

} // namespace eng
#endif
