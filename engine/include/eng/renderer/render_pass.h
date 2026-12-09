#ifndef RENDER_PASS_H
#define RENDER_PASS_H
#include <eng/renderer/render_camera.h>

#include <cstdint>
#include <vector>
namespace eng {
class GraphicsAPI;
struct DrawCommand;
struct LightComponent;
struct RenderQueue;
class Framebuffer;
class CubemapTexture;

enum class RenderStage : std::uint8_t {
  PreGeometry,
  Opaque,
  Masked,
  Transparent,
  PrePostProcess,
  PostProcess,
  Debug,
};

struct RenderContext {
  GraphicsAPI &graphicsAPI;
  const RenderCamera &camera;

  RenderQueue &renderQueue;

  Framebuffer &sceneTarget;
  Framebuffer &outputTarget;
  CubemapTexture &skybox;
  int skyboxUnit;

  std::vector<LightComponent> &pointLights;
  std::vector<LightComponent> &directionalLights;
  std::vector<LightComponent> &spotLights;
};
class RenderPass {
public:
  virtual ~RenderPass() = default;

  virtual RenderStage Stage() const = 0;
  virtual void Init() {}
  virtual void Execute(RenderContext &context) = 0;
  virtual const char *Name() const = 0;
};
} // namespace eng
#endif // !RENDER_PASS_H
