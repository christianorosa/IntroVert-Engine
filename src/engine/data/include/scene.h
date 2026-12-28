#pragma once

#include <string>
#include <vector>

#include "../../maths/include/Vector3D.h"
#include "../../maths/include/Transform.h"

struct SceneColor
{
    unsigned char r = 255;
    unsigned char g = 255;
    unsigned char b = 255;
};

enum class SceneObjectType
{
    Line,
    Rectangle,
    Circle,
    Cube
};

struct SceneObject
{
    std::string name;

    SceneObjectType type = SceneObjectType::Line;

    IntroVert::Transform transform;

    SceneColor color;

    float width = 0.0f;
    float height = 0.0f;
    float radius = 0.0f;
};

struct Scene
{
    std::vector<SceneObject> objects;
};