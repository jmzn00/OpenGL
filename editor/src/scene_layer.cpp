#include "scene_layer.h"
#include "eng/entity/components/camera/camera_component.h"
#include "eng/entity/entity.h"
#include "eng/renderer/render_camera.h"
#include "eng/renderer/viewport.h"
#include <chrono>
#include <gtc/matrix_transform.hpp>

namespace eng {
SceneLayer::SceneLayer(EngineContext &ctx, Scene &scene,
                       EditorContext &editorContext)
    : Layer("SceneLayer"), m_engineContext{ctx}, m_scene{scene},
      m_editorContext{editorContext} {
  ctx.GetLogger().Info("[SceneLayer] Initialized");

  m_input = &ctx.GetInput();
}
void SceneLayer::OnAttach() {
  Window &window = m_engineContext.GetWindow();
  Camera &camera = m_editorContext.GetEditorCamera();

  camera.SetViewportSize(window.GetWidth(), window.GetHeight());
  camera.Pitch = -90.0f;
  camera.Yaw = 0.0f;

  m_engineContext.WindowResizeEvents().Subscribe(
      [this](const WindowResizeEvent &e) {
        Camera &cam = m_editorContext.GetEditorCamera();
        cam.SetViewportSize(e.Width, e.Height);
        m_cameraWidth = e.Width;
        m_cameraHeight = e.Height;
      });
}
void SceneLayer::Update(float dt) {
  using Clock = std::chrono::steady_clock;
  const auto start = Clock::now();

  Viewport &viewport = m_editorContext.GetSceneViewport();

  UpdateCamera(dt, m_editorContext.GetSceneViewport());
  viewport.ApplyPendingResize();

  const uint32_t width = viewport.GetWidth();
  const uint32_t height = viewport.GetHeight();

  Camera &camera = m_editorContext.GetEditorCamera();
  if (width != m_cameraWidth || height != m_cameraHeight) {
    camera.SetViewportSize(width, height);
    m_cameraWidth = width;
    m_cameraHeight = height;
  }
  viewport.SetRenderArea();

  m_scene.Update(dt);
  const RenderCamera renderCamera{camera.GetView(), camera.GetProjection(),
                                  camera.GetPosition()};
  m_scene.Render(renderCamera, viewport.GetSceneTarget(),
                 viewport.GetOutputTarget());

  const Entity *mainCamera = m_scene.GetMainCamera();
  if (mainCamera) {
    Viewport &gameViewport = m_editorContext.GetGameViewport();
    gameViewport.ApplyPendingResize();
    const uint32_t gameWidth = gameViewport.GetWidth();
    const uint32_t gameHeight = gameViewport.GetHeight();
    if (gameWidth > 0 && gameHeight > 0) {
      const auto &lens = mainCamera->GetComponent<CameraComponent>();
      const glm::mat4 world = m_scene.GetWorldTransform(*mainCamera);
      const glm::vec3 position(world[3]);
      const glm::vec3 forward = -glm::normalize(glm::vec3(world[2]));
      const glm::vec3 up = glm::normalize(glm::vec3(world[1]));
      const RenderCamera gameRenderCamera{
          glm::lookAt(position, position + forward, up),
          glm::perspective(glm::radians(lens.GetFov()),
                           static_cast<float>(gameWidth) / gameHeight,
                           lens.GetNear(), lens.GetFar()),
          position};
      gameViewport.SetRenderArea();
      m_scene.Render(gameRenderCamera, gameViewport.GetSceneTarget(),
                     gameViewport.GetOutputTarget());
    }
  }

  const double elapsedMs =
      std::chrono::duration<double, std::milli>(Clock::now() - start).count();
  Profiler::Get().AddCpuRenderMs(elapsedMs);
}
void SceneLayer::UpdateCamera(float dt, Viewport &viewport) {
  if (!viewport.GetFocused())
    return;

  float cameraSpeed = 1.0f * dt;
  const float rotationSensitivity = 0.1f;

  Camera &camera = m_editorContext.GetEditorCamera();

  glm::vec3 cameraPosition = camera.GetPosition();

  if (m_input->IsKeyPressed(GLFW_KEY_LEFT_SHIFT)) {
    cameraSpeed *= 4.0f;
  }
  if (m_input->IsKeyPressed(GLFW_KEY_W)) {
    cameraPosition += cameraSpeed * camera.GetForward();
  }
  if (m_input->IsKeyPressed(GLFW_KEY_S)) {
    cameraPosition -= cameraSpeed * camera.GetForward();
  }
  if (m_input->IsKeyPressed(GLFW_KEY_D)) {
    cameraPosition += cameraSpeed * camera.GetRight();
  }
  if (m_input->IsKeyPressed(GLFW_KEY_A)) {
    cameraPosition -= cameraSpeed * camera.GetRight();
  }
  if (m_input->IsKeyPressed(GLFW_KEY_Q)) {
    cameraPosition -= cameraSpeed * camera.GetUp();
  }
  if (m_input->IsKeyPressed(GLFW_KEY_E)) {
    cameraPosition += cameraSpeed * camera.GetUp();
  }

  camera.MoveTo(cameraPosition);

  const glm::vec2 mouseDelta = m_input->MouseDelta();

  camera.Yaw += mouseDelta.x * rotationSensitivity;

  camera.Pitch -= mouseDelta.y * rotationSensitivity;

  camera.Pitch = glm::clamp(camera.Pitch, -89.0f, 89.0f);

  camera.Look(camera.Pitch, camera.Yaw);
}
} // namespace eng
