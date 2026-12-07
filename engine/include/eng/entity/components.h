#ifndef COMPONENTS_H
#define COMPONENTS_H
#include <detail/type_vec.hpp>
#include <eng/graphics/light/light.h>
#include <eng/graphics/material/material.h>
#include <eng/graphics/shader_program.h>
#include <eng/math/bounds.h>
#include <eng/renderer/mesh.h>
#include <eng/renderer/model.h>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <gtx/quaternion.hpp>
#include <memory>
#include <vector>

namespace eng {
struct PhysicsBodyComponent {
  enum PhsycisBodyType { Static, Dynamic };
  PhsycisBodyType type = PhsycisBodyType::Static;
  glm::vec3 boxHalfExtents{0.5f, 0.5f, 0.5f};
  float density = 1.0f;
  float friction = 0.3f;
};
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

private:
  glm::vec3 m_translation{0.0f};
  glm::vec3 m_rotation{0.0f};
  glm::vec3 m_scale{1.0f};
  glm::vec3 m_forward{0.0};

  mutable glm::mat4 m_localMatrix{1.0f};
  mutable bool m_dirty = true;
};
struct ModelComponent {
public:
  void SetModel(std::shared_ptr<Model> model) { m_model = std::move(model); }
  const Model *GetModel() const { return m_model.get(); }
  const Bounds *GetLocalBounds() const {
    return m_model ? &m_model->GetBounds() : nullptr;
  }

private:
  std::shared_ptr<Model> m_model = nullptr;
};
struct MeshComponent {
  MeshComponent(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material)
      : mesh(mesh), material{material} {}
  void Draw() const {
    if (mesh) {
      mesh->Bind();
      mesh->Draw();
    }
  }
  std::shared_ptr<Mesh> mesh;
  std::shared_ptr<Material> material;
};
struct LightComponent {
  LightType type{LightType::Spot};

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

struct RelationshipComponent {
  std::optional<uint32_t> parent;
  std::vector<uint32_t> children;
};
struct BoundsComponent {
  Bounds local;
};
} // namespace eng
#endif // !COMPONENTS_H
