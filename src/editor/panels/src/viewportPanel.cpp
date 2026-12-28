#include "../include/viewportPanel.h"
#include "../../../engine/graphics/framebuffer.h"
#include <imgui.h>

namespace Editor::ViewportPanel
{
    namespace { Graphics::Framebuffer s_Framebuffer; }

    void Render()
    {
        ImGui::SetNextWindowSize(ImVec2(480, 320), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("Viewport"))
        {
            const ImVec2 size = ImGui::GetContentRegionAvail();
            if (size.x >= 1.0f && size.y >= 1.0f)
            {
                if (s_Framebuffer.Resize(static_cast<int>(size.x), static_cast<int>(size.y)) &&
                    s_Framebuffer.RenderPreview())
                {
                    ImGui::Image(static_cast<ImTextureID>(s_Framebuffer.GetColorTexture()),
                        size, ImVec2(0, 1), ImVec2(1, 0));
                }
                else
                    ImGui::TextUnformatted("Framebuffer unavailable");
            }
        }
        ImGui::End();
    }

    void Shutdown() { s_Framebuffer.Destroy(); }
}
