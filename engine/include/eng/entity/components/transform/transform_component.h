#ifndef TRANSFORM_COMPONENT
#define TRANSFORM_COMPONENT

#include <detail/func_geometric.hpp>
#include <detail/type_vec.hpp>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <gtc/quaternion.hpp>
#include <gtx/quaternion.hpp>

namespace eng {
struct TransformComponent {
  TransformComponent() = default;

  void SetPosition(const glm::vec3 &position) {
    m_translation = position;
    m_dirty = true;
  }
  void SetRotation(const glm::vec3 &rotation) {
    m_rotation = rotation;
    m_dirty = true;
  }
  void SetScale(const glm::vec3 &scale) {
    m_scale = scale;
    m_dirty = true;
  }
  glm::mat4 &GetTransform() const {
    if (m_dirty) {
      m_localMatrix = glm::translate(glm::mat4(1.0f), m_translation) *
                      glm::toMat4(glm::quat(m_rotation)) *
                      glm::scale(glm::mat4(1.0), m_scale);

      m_dirty = false;
    }
    return m_localMatrix;
  }
  glm::vec3 GetPosition() const { return m_translation; }
  glm::vec3 GetRotation() const { return m_rotation; }
  glm::vec3 GetScale() const { return m_scale; }
  glm::vec3 GetForward() const {
    const glm::quat orientation(m_rotation);
    return orientation * glm::vec3(0.0f, 0.0f, -1.0f);
  }
  glm::vec3 GetUp() const {
    return glm::quat(m_rotation) * glm::vec3(0.0f, 1.0f, 0.0f);
  }
  glm::vec3 GetRight() const {
    return glm::quat(m_rotation) * glm::vec3(1.0f, 0.0f, 0.0f);
  }
  glm::vec3 GetFlatForward() const {
    auto fwd = GetForward();
    return glm::normalize(glm::vec3(fwd.x, 0.0f, fwd.z));
  }

private:
  glm::vec3 m_translation{0.0f};
  glm::vec3 m_rotation{0.0f};
  glm::vec3 m_scale{1.0f};

  mutable glm::mat4 m_localMatrix{1.0f};
  mutable bool m_dirty = true;
};

} // namespace eng
#endif
