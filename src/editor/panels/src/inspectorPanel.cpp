#include "../include/inspectorPanel.h"
#include "../../include/editorContext.h"
#include <imgui.h>
#include <cmath>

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

        bool EditVector(const char* label, IntroVert::Vector3D& value, float speed)
        {
            float components[3] = { value.x, value.y, value.z };
            if (!ImGui::DragFloat3(label, components, speed, 0.0f, 0.0f, "%.3f"))
                return false;

            if (!std::isfinite(components[0]) ||
                !std::isfinite(components[1]) ||
                !std::isfinite(components[2]))
                return false;

            value = IntroVert::Vector3D(components[0], components[1], components[2]);
            return true;
        }
    }

    void Render(EditorContext& context)
    {
        if (ImGui::Begin("Inspector"))
        {
            SceneObject* object = context.GetSelectedObject();
            if (!object)
                ImGui::TextDisabled("No object selected");
            else
            {
                ImGui::Text("Name: %s", object->name.c_str());
                ImGui::Text("Type: %s", TypeName(object->type));
                ImGui::Separator();
                ImGui::TextUnformatted("Transform");
                ImGui::PushID(object);
                auto& transform = object->transform;
                bool changed = EditVector("Position", transform.position, 0.1f);
                changed |= EditVector("Rotation (deg)", transform.rotation, 1.0f);
                changed |= EditVector("Scale", transform.scale, 0.05f);

                if (ImGui::Button("Reset Transform"))
                {
                    transform.position = IntroVert::Vector3D(0.0f, 0.0f, 0.0f);
                    transform.rotation = IntroVert::Vector3D(0.0f, 0.0f, 0.0f);
                    transform.scale = IntroVert::Vector3D(1.0f, 1.0f, 1.0f);
                    changed = true;
                }

                if (changed)
                    transform.UpdateMatrix();
                ImGui::PopID();
            }
        }
        ImGui::End();
    }
}
