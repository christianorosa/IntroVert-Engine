#include "../include/editor.h"
#include "../include/editorContext.h"
#include "../panels/include/sceneHierarchyPanel.h"
#include "../panels/include/inspectorPanel.h"
#include "../panels/include/viewportPanel.h"
#include <imgui.h>
#include <imgui_internal.h>
#include <cstdio>
#include "../../engine/graphics/sceneRenderer.h"

namespace Editor
{
    namespace
    {
        bool s_Initialized = false;
        EditorContext s_Context;
        bool s_ResetLayout = false;

        void RenderDockspace()
        {
            const ImGuiViewport* viewport = ImGui::GetMainViewport();
            // Match the existing DockSpaceOverViewport(0, ...) ID so saved layouts survive.
            char hostName[32];
            std::snprintf(hostName, sizeof(hostName), "WindowOverViewport_%08X",
                static_cast<unsigned int>(viewport->ID));
            const ImGuiID dockspace = ImHashStr("DockSpace", 0, ImHashStr(hostName));

            if ((s_ResetLayout || !ImGui::DockBuilderGetNode(dockspace)) &&
                viewport->WorkSize.x >= 1.0f && viewport->WorkSize.y >= 1.0f)
            {
                ImGui::DockBuilderRemoveNode(dockspace);
                ImGui::DockBuilderAddNode(dockspace, ImGuiDockNodeFlags_DockSpace);
                ImGui::DockBuilderSetNodePos(dockspace, viewport->WorkPos);
                ImGui::DockBuilderSetNodeSize(dockspace, viewport->WorkSize);

                ImGuiID center = dockspace;
                ImGuiID left = 0, right = 0;
                ImGui::DockBuilderSplitNode(center, ImGuiDir_Left, 0.22f, &left, &center);
                ImGui::DockBuilderSplitNode(center, ImGuiDir_Right, 0.26f / 0.78f, &right, &center);

                ImGui::DockBuilderDockWindow("Scene Hierarchy", left);
                ImGui::DockBuilderDockWindow("Viewport", center);
                ImGui::DockBuilderDockWindow("Inspector", right);
                ImGui::DockBuilderFinish(dockspace);
                s_ResetLayout = false;
            }

            ImGui::DockSpaceOverViewport(dockspace, viewport);
        }
    }

    bool Init()
    {
        if (s_Initialized)
            return true;
        if (!ImGui::GetCurrentContext())
            return false;
        s_Context = EditorContext{};
        if (!Graphics::SceneRenderer::Init())
            return false;
        s_Initialized = true;
        return true;
    }

    void Update(double deltaTime)
    {
        s_Context.deltaTime = deltaTime;
    }

    void Render()
    {
        if (!s_Initialized)
            return;

        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("View"))
            {
                ImGui::MenuItem("ImGui Demo", nullptr, &s_Context.showDemoWindow);
                ImGui::Separator();
                if (ImGui::MenuItem("Reset Layout"))
                    s_ResetLayout = true;
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // Submit the dockspace before any dockable editor windows.
        RenderDockspace();

        SceneHierarchyPanel::Render(s_Context);
        InspectorPanel::Render(s_Context);
        ViewportPanel::Render(s_Context);

        if (s_Context.showDemoWindow)
            ImGui::ShowDemoWindow(&s_Context.showDemoWindow);
    }

    void Shutdown()
    {
        ViewportPanel::Shutdown();
        Graphics::SceneRenderer::Shutdown();
        s_Context = EditorContext{};
        s_ResetLayout = false;
        s_Initialized = false;
    }
}
