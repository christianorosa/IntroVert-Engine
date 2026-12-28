#pragma once

#include "../../engine/data/include/scene.h"

#include "editorCamera.h"
#include <optional>
#include <cstddef>

namespace Editor
{
    struct EditorContext
    {
        Scene scene;
        EditorCamera camera;
        double deltaTime = 0.0;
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
