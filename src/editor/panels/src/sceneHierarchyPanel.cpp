#include "../include/sceneHierarchyPanel.h"
#include "../../include/editorContext.h"
#include <imgui.h>
#include <string>
#include <utility>

namespace Editor::SceneHierarchyPanel
{
    void Render(EditorContext& context)
    {
        if (ImGui::Begin("Scene Hierarchy"))
        {
            if (ImGui::Button("Add Cube"))
            {
                SceneObject object;
                object.name = "Cube " + std::to_string(context.scene.objects.size() + 1);
                object.type = SceneObjectType::Cube;
                object.transform.UpdateMatrix();
                context.scene.objects.push_back(std::move(object));
                context.selectedObject = context.scene.objects.size() - 1;
            }
            ImGui::SameLine();
            if (ImGui::Button("Deselect"))
                context.selectedObject.reset();
            ImGui::Separator();
            if (context.scene.objects.empty())
                ImGui::TextDisabled("No objects");
            for (std::size_t i = 0; i < context.scene.objects.size(); ++i)
            {
                const auto id = std::to_string(i);
                ImGui::PushID(id.c_str());
                const auto& object = context.scene.objects[i];
                const bool selected = context.selectedObject && *context.selectedObject == i;
                if (ImGui::Selectable(object.name.empty() ? "(Unnamed)" : object.name.c_str(), selected))
                    context.selectedObject = i;
                ImGui::PopID();
            }
        }
        ImGui::End();
    }
}
