#pragma once
#include <windows.h>
#include "../../../src/engine/maths/include/Vector2D.h"
#include "../../../src/engine/maths/include/Vector3D.h"
#include "../../../src/engine/maths/include/Matrix.h"
#include "../../../src/engine/maths/include/Transform.h"
#include "../../engine/maths/include/Camera.h"



namespace Graphics
{
      
    extern bfp::Vector3D vectorMatrix;
    extern bfp::Vector3D world;

    
    typedef COLORREF color;

    struct Color
    {
        static color paint(
            unsigned char red,
            unsigned char green,
            unsigned char blue
        );
    };

    static int g_Width = 800;
    static int g_Height = 600;

    bool Init(HWND hwnd);
    void Resize(int width, int height);

    void Clear(
        color topLeft,
        color topRight,
        color bottomLeft,
        color bottomRight
    );


	void drawCamera(bfp::Camera& g_camera, const bfp::Matrix4x4& viewProjectionMatrix, color& color);

    void DrawRect(
        int x,
        int y,
        int width,
        int height,
        color& color
    );

    void DrawLine(
        int x1,
        int y1,
        int x2,
        int y2,
        color& color
    );

    void DrawCircle(
        const bfp::Vector3D& position,
        int radius,
        const bfp::Matrix4x4& transform,
        color& color
    );

    bool ProjectPoint(
        const bfp::Vector3D& point,
        int& screenX,
        int& screenY
    );

    bfp::Vector2D Project(
        const bfp::Vector3D& position
    );

    void DrawCube(
        const bfp::Matrix4x4& transform,
        const bfp::Matrix4x4& viewMatrix,
        color& drawColor
    );

    void Display();
    void Shutdown();
}

