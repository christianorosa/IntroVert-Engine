#pragma once
#include <imgui.h>

namespace EditorTheme
{
    inline void ApplyMatrix()
    {
        ImGui::StyleColorsDark();
        auto& style = ImGui::GetStyle();
        auto* c = style.Colors;
        const ImVec4 bg(0.035f, 0.065f, 0.045f, 1.0f);
        const ImVec4 panel(0.065f, 0.12f, 0.08f, 1.0f);
        const ImVec4 normal(0.12f, 0.25f, 0.16f, 1.0f);
        const ImVec4 hover(0.16f, 0.39f, 0.23f, 1.0f);
        const ImVec4 active(0.20f, 0.52f, 0.29f, 1.0f);
        const ImVec4 accent(0.36f, 0.91f, 0.49f, 1.0f);
        c[ImGuiCol_Text] = ImVec4(0.75f, 0.94f, 0.79f, 1.0f);
        c[ImGuiCol_TextDisabled] = ImVec4(0.40f, 0.56f, 0.44f, 1.0f);
        c[ImGuiCol_WindowBg] = c[ImGuiCol_ChildBg] = c[ImGuiCol_PopupBg] = bg;
        c[ImGuiCol_TitleBg] = c[ImGuiCol_TitleBgCollapsed] = c[ImGuiCol_MenuBarBg] = panel;
        c[ImGuiCol_TitleBgActive] = normal;
        c[ImGuiCol_Border] = c[ImGuiCol_Separator] = normal;
        c[ImGuiCol_FrameBg] = c[ImGuiCol_Button] = c[ImGuiCol_Header] = normal;
        c[ImGuiCol_FrameBgHovered] = c[ImGuiCol_ButtonHovered] = c[ImGuiCol_HeaderHovered] = hover;
        c[ImGuiCol_FrameBgActive] = c[ImGuiCol_ButtonActive] = c[ImGuiCol_HeaderActive] = active;
        c[ImGuiCol_Tab] = c[ImGuiCol_TabDimmed] = panel;
        c[ImGuiCol_TabHovered] = hover;
        c[ImGuiCol_TabSelected] = c[ImGuiCol_TabDimmedSelected] = normal;
        c[ImGuiCol_TabSelectedOverline] = accent;
        c[ImGuiCol_TabDimmedSelectedOverline] = hover;
        c[ImGuiCol_CheckMark] = c[ImGuiCol_SliderGrab] = c[ImGuiCol_SliderGrabActive] = accent;
        c[ImGuiCol_DockingPreview] = ImVec4(0.36f, 0.91f, 0.49f, 0.55f);
        c[ImGuiCol_DockingEmptyBg] = bg;
        c[ImGuiCol_ScrollbarBg] = bg;
        c[ImGuiCol_ScrollbarGrab] = normal;
        c[ImGuiCol_ScrollbarGrabHovered] = hover;
        c[ImGuiCol_ScrollbarGrabActive] = active;
        c[ImGuiCol_ResizeGrip] = normal;
        c[ImGuiCol_ResizeGripHovered] = hover;
        c[ImGuiCol_ResizeGripActive] = active;
        c[ImGuiCol_SeparatorHovered] = hover;
        c[ImGuiCol_SeparatorActive] = active;
        c[ImGuiCol_TextSelectedBg] = hover;
        c[ImGuiCol_NavCursor] = accent;
        style.FrameRounding = 3.0f;
        style.TabRounding = 3.0f;
    }
}
