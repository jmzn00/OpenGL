#ifndef CAMERA_COMPONENT_H
#define CAMERA_COMPONENT_H

#include <cstdint>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

namespace eng {
class CameraComponent final {
public:
  CameraComponent() {

  };
  CameraComponent(float fov, float nearPlane, float farPlane)
      : m_fov(fov), m_near(nearPlane), m_far(farPlane) {}
  CameraComponent(const CameraComponent &) = delete;
  CameraComponent(CameraComponent &&) = delete;
  CameraComponent &operator=(const CameraComponent &) = delete;
  CameraComponent &operator=(CameraComponent &&) = delete;

  void SetViewportSize(std::uint32_t w, std::uint32_t h) {
    m_projection = glm::perspective(glm::radians(m_fov),
                                    static_cast<float>(w) / h, m_near, m_far);
  }
  void SetNear(float near) { m_near = near; }
  void SetFar(float far) { m_far = far; }
  void SetFov(float fov) { m_fov = fov; }

  float GetFov() const { return m_fov; }
  float GetNear() const { return m_near; }
  float GetFar() const { return m_far; }

  const glm::mat4 &GetProjection() const { return m_projection; }
  const glm::mat4 &GetView() const { return m_view; }

private:
  glm::mat4 m_projection{1.0};
  glm::mat4 m_view{1.0};
  float m_fov{45.0f};
  float m_near{0.1f};
  float m_far{100.0f};
};
} // namespace eng
#endif
