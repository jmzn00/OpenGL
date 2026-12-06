#ifndef GAME_LAYER_H
#define GAME_LAYER_H

#include <eng/camera/camera.h>
#include <eng/core/engine_context.h>
#include <eng/core/layer.h>
#include <eng/scene/scene.h>

namespace eng {
class GameLayer final : public Layer {
public:
  GameLayer(EngineContext &ctx, Scene &scene);

  void OnAttach() override;
  void OnDetach() override;
  void Update(float dt) override;

private:
  EngineContext &m_engine;
  Scene &m_scene;
};
} // namespace eng
#endif // !GAME_LAYER_H
