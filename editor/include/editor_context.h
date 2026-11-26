#ifndef EDITOR_CONTEXT_H
#define EDITOR_CONTEXT_H

#include <cstdint>
#include <eng/command/command_executor.h>
#include <eng/renderer/viewport.h>
#include <eng/scene/scene.h>
#include <eng/camera/camera.h>

namespace eng
{
	class EditorContext
	{
	public:
		EditorContext(CommandExecutor& commandExecutor, Scene& scene, Viewport& sceneViewport)
			: m_commandExecutor{ commandExecutor }, m_currentScene{ scene }, m_sceneViewport{ sceneViewport }
		{
		}		

		void SetSelectedEntityId(std::uint32_t entityId)
		{
			m_selectedEntityId = entityId;
		}
		std::uint32_t GetSelectedEntityId() const
		{
			return m_selectedEntityId;
		}
		CommandExecutor& GetCommandExecutor() const
		{
			return m_commandExecutor;
		}
		Scene& GetCurrentScene() const
		{
			return m_currentScene;
		}
		Viewport& GetSceneViewport()
		{
			return m_sceneViewport;
		}
		Camera& GetEditorCamera()
		{
			return m_editorCamera;
		}
	private:
		Viewport& m_sceneViewport;
		std::uint32_t m_selectedEntityId{};
		CommandExecutor& m_commandExecutor;
		Scene& m_currentScene;
		Camera m_editorCamera{};

	};
}
#endif // !EDITOR_CONTEXT_H
