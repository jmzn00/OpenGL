#ifndef EDITOR_CONTEXT_H
#define EDITOR_CONTEXT_H

#include <cstdint>
#include <eng/camera/camera.h>
#include <eng/command/command_executor.h>
#include <eng/renderer/viewport.h>
#include <eng/scene/scene.h>

namespace eng {
class EditorContext {
public:
  EditorContext(CommandExecutor &commandExecutor, Scene &scene,
                Viewport &sceneViewport, Viewport &gameViewport)
      : m_commandExecutor{commandExecutor}, m_currentScene{scene},
        m_sceneViewport{sceneViewport}, m_gameViewport(gameViewport) {}

  void SetSelectedEntityId(std::uint32_t entityId) {
    m_selectedEntityId = entityId;
  }
  std::uint32_t GetSelectedEntityId() const { return m_selectedEntityId; }
  CommandExecutor &GetCommandExecutor() const { return m_commandExecutor; }
  Scene &GetCurrentScene() const { return m_currentScene; }
  Viewport &GetSceneViewport() { return m_sceneViewport; }
  Viewport &GetGameViewport() { return m_gameViewport; }
  Camera &GetEditorCamera() { return m_editorCamera; }

private:
  Viewport &m_gameViewport;
  Viewport &m_sceneViewport;
  std::uint32_t m_selectedEntityId{};
  CommandExecutor &m_commandExecutor;
  Scene &m_currentScene;
  Camera m_editorCamera{};
};
} // namespace eng
#endif // !EDITOR_CONTEXT_H
