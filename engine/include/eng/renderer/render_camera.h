#ifndef RENDER_CAMERA_H
#define RENDER_CAMERA_H

#include <mat4x4.hpp>
#include <vec3.hpp>

namespace eng {
struct RenderCamera {
  glm::mat4 view;
  glm::mat4 projection;
  glm::vec3 position;
};
} // namespace eng

#endif // !RENDER_CAMERA_H
