#pragma once

#include <windows.h>

namespace Input
{
    bool Init();
    void Update();
    void Shutdown();

    // Teclado.
    bool IsKeyDown(int key);
    bool IsKeyPressed(int key);
    bool IsKeyReleased(int key);

    // Ratón.
    bool SetMouseCapture(HWND window, bool enabled);
    int GetMouseDeltaX();
    int GetMouseDeltaY();
    bool IsMouseCaptured();
}