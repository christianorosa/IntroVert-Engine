#include "../include/inspectorPanel.h"
#include "../../include/editorContext.h"
#include <imgui.h>

namespace Editor::InspectorPanel
{
    namespace
    {
        const char* TypeName(SceneObjectType type)
        {
            switch (type)
            {
                case SceneObjectType::Line: return "Line";
                case SceneObjectType::Rectangle: return "Rectangle";
                case SceneObjectType::Circle: return "Circle";
                case SceneObjectType::Cube: return "Cube";
            }
            return "Unknown";
        }

        void ShowVector(const char* label, const IntroVert::Vector3D& value)
        {
            ImGui::Text("%s: %.3f, %.3f, %.3f", label,
                static_cast<double>(value.x), static_cast<double>(value.y),
                static_cast<double>(value.z));
        }
    }

    void Render(EditorContext& context)
    {
        if (ImGui::Begin("Inspector"))
        {
            const SceneObject* object = context.GetSelectedObject();
            if (!object)
                ImGui::TextDisabled("No object selected");
            else
            {
                ImGui::Text("Name: %s", object->name.c_str());
                ImGui::Text("Type: %s", TypeName(object->type));
                ImGui::Separator();
                ImGui::TextUnformatted("Transform");
                ShowVector("Position", object->transform.position);
                ShowVector("Rotation", object->transform.rotation);
                ShowVector("Scale", object->transform.scale);
            }
        }
        ImGui::End();
    }
}
