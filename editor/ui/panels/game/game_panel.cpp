#include "game_panel.h"
#include "eng/core/engine_context.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <imgui.h>

namespace eng {

bool GamePanel::Init(EngineContext &ctx) { return true; }
void GamePanel::Update(float dt) {}
void GamePanel::Draw() {
  if (ImGui::Begin("Game")) {
    const ImVec2 size = ImGui::GetContentRegionAvail();

    const auto width =
        static_cast<std::uint32_t>(std::max(1.0f, std::floor(size.x)));
    const auto height =
        static_cast<std::uint32_t>(std::max(1.0f, std::floor(size.y)));

    m_viewport.RequestResize(width, height);

    if (!m_scene.GetMainCamera()) {
      ImGui::TextUnformatted("No game camera");
    } else if (m_viewport.GetWidth() > 0 && m_viewport.GetHeight() > 0) {
      ImGui::Image(static_cast<ImTextureID>(m_viewport.GetOutputTexture()), size,
                   ImVec2(0, 1), ImVec2(1, 0));
    }
    bool hovered = ImGui::IsWindowHovered();
    m_focused = hovered;

    m_viewport.SetFocused(m_focused);
  }
  ImGui::End();
}
void GamePanel::Destroy() {}
} // namespace eng
