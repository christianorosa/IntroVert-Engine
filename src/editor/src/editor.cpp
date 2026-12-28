#include "../include/editor.h"
#include "../include/editorContext.h"
#include "../panels/include/sceneHierarchyPanel.h"
#include "../panels/include/inspectorPanel.h"
#include "../panels/include/viewportPanel.h"
#include <imgui.h>

namespace Editor
{
    namespace
    {
        bool s_Initialized = false;
        EditorContext s_Context;
    }

    bool Init()
    {
        if (s_Initialized)
            return true;
        if (!ImGui::GetCurrentContext())
            return false;
        s_Context = EditorContext{};
        s_Initialized = true;
        return true;
    }

    void Update(double deltaTime)
    {
        (void)deltaTime;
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
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // Submit the dockspace before any dockable editor windows.
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

        SceneHierarchyPanel::Render(s_Context);
        InspectorPanel::Render(s_Context);
        ViewportPanel::Render();

        if (s_Context.showDemoWindow)
            ImGui::ShowDemoWindow(&s_Context.showDemoWindow);
    }

    void Shutdown()
    {
        ViewportPanel::Shutdown();
        s_Context = EditorContext{};
        s_Initialized = false;
    }
}
