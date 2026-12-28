#pragma once

#include "../../engine/data/include/scene.h"

#include <optional>
#include <cstddef>

namespace Editor
{
    struct EditorContext
    {
        Scene scene;
        std::optional<std::size_t> selectedObject;

        SceneObject* GetSelectedObject()
        {
            if (!selectedObject || *selectedObject >= scene.objects.size())
                return nullptr;
            return &scene.objects[*selectedObject];
        }
        bool showDemoWindow = false;
    };
}
