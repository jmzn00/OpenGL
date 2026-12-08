#ifndef RENDER_QUEUE_H
#define RENDER_QUEUE_H

#include <eng/camera/camera.h>
#include <eng/graphics/graphics_api.h>
#include <eng/graphics/material/material.h>
#include <eng/renderer/draw_command.h>
#include <eng/renderer/mesh.h>
#include <vector>

namespace eng {
struct RenderCommand {
  Mesh *mesh = nullptr;
};
struct CameraData {
  // viewMatrix
  // projectionMatrix
};
struct RenderQueue {
  std::vector<DrawCommand> opaque;
  std::vector<DrawCommand> masked;
  std::vector<DrawCommand> transparent;
  std::vector<DrawCommand> commands;

  void Clear() {
    opaque.clear();
    masked.clear();
    transparent.clear();
    commands.clear();
  }
  void Submit(const DrawCommand &cmd) {
    switch (cmd.material->GetAlphaMode()) {
    case AlphaMode::Opaque:
      opaque.push_back(cmd);
      break;
    case AlphaMode::Mask:
      masked.push_back(cmd);
      break;
    case AlphaMode::Blend:
      transparent.push_back(cmd);
      break;
    }
  }
};
} // namespace eng
#endif // !RENDER_QUEUE_H
