#include "../include/viewportPanel.h"
#include "../../../engine/graphics/framebuffer.h"
#include "../../include/editorContext.h"
#include <imgui.h>
#include "../../../engine/graphics/sceneRenderer.h"

namespace Editor::ViewportPanel
{
    namespace { Graphics::Framebuffer s_Framebuffer; bool s_Navigating = false; bool s_ShowGrid = true; bool s_ShowAxes = true; }

    void Render(EditorContext& context)
    {
        ImGui::SetNextWindowSize(ImVec2(480, 320), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("Viewport"))
        {
            if (ImGui::Button("Reset Camera"))
                context.camera.Reset();
            ImGui::Checkbox("Grid", &s_ShowGrid);
            ImGui::SameLine();
            ImGui::Checkbox("Axes", &s_ShowAxes);
            const auto position = context.camera.GetPosition();
            ImGui::Text("Camera: %.2f, %.2f, %.2f", position.x, position.y, position.z);
            bool navigating = false;
            const ImVec2 size = ImGui::GetContentRegionAvail();
            if (size.x >= 1.0f && size.y >= 1.0f)
            {
                if (s_Framebuffer.Resize(static_cast<int>(size.x), static_cast<int>(size.y)) &&
                    s_Framebuffer.Render([&] {
                        const auto view = context.camera.GetViewMatrix();
                        const auto projection = context.camera.GetProjectionMatrix(
                            static_cast<float>(static_cast<int>(size.x)) / static_cast<int>(size.y));
                        Graphics::SceneRenderer::Render(context.scene, view, projection);
                        Graphics::SceneRenderer::RenderGrid(view, projection, s_ShowGrid, s_ShowAxes);
                    }))
                {
                    ImGui::Image(static_cast<ImTextureID>(s_Framebuffer.GetColorTexture()),
                        size, ImVec2(0, 1), ImVec2(1, 0));
                    const bool hovered = ImGui::IsItemHovered();
                    navigating = hovered && ImGui::IsMouseDown(ImGuiMouseButton_Right)
                        && (s_Navigating || ImGui::IsMouseClicked(ImGuiMouseButton_Right))
                        && !ImGui::GetIO().WantTextInput;
                    if (navigating)
                    {
                        const auto axis = [](ImGuiKey positive, ImGuiKey negative)
                        {
                            return float(ImGui::IsKeyDown(positive)) - float(ImGui::IsKeyDown(negative));
                        };
                        const auto delta = ImGui::GetIO().MouseDelta;
                        context.camera.Navigate(axis(ImGuiKey_W, ImGuiKey_S),
                            axis(ImGuiKey_D, ImGuiKey_A), axis(ImGuiKey_E, ImGuiKey_Q),
                            s_Navigating ? delta.x : 0.0f, s_Navigating ? delta.y : 0.0f,
                            ImGui::GetIO().KeyShift, context.deltaTime);
                    }
                }
                else
                    ImGui::TextUnformatted("Framebuffer unavailable");
            }
            s_Navigating = navigating;
        }
        else s_Navigating = false;
        ImGui::End();
    }

    void Shutdown() { s_Framebuffer.Destroy(); s_Navigating = false; }
}
