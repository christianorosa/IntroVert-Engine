#pragma once

namespace Input
{
    bool Init();
    void Update();
    void Shutdown();

    bool IsKeyDown(int key);
    bool IsKeyPressed(int key);
    bool IsKeyReleased(int key);
}