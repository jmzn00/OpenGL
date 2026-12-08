#ifndef MESH_COMPONENT_H
#define MESH_COMPONENT_H

#include "eng/graphics/material/material.h"
#include "eng/renderer/mesh.h"
#include <memory>

namespace eng {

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
} // namespace eng
#endif // !MESH_COMPONENT_H
#define MESH_COMPONENT_H
