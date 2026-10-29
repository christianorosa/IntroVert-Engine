#pragma once

#include <windows.h>

namespace Graphics
{
    bool Init(HWND hwnd);
    void Resize(int width, int height);

    void Clear(
        float red,
        float green,
        float blue,
        float alpha
    );

    void DrawTriangle();
    void Display();
    void Shutdown();
}