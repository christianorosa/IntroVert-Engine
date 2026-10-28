#include "../include/Input.h"

#include <windows.h>

namespace Input
{
    namespace
    {
        bool g_CurrentKeys[256] = {};
        bool g_PreviousKeys[256] = {};
    }

    bool Init()
    {
        for (int key = 0; key < 256; ++key)
        {
            g_CurrentKeys[key] = false;
            g_PreviousKeys[key] = false;
        }

        return true;
    }

    void Update()
    {
        for (int key = 0; key < 256; ++key)
        {
            g_PreviousKeys[key] = g_CurrentKeys[key];
            g_CurrentKeys[key] =
                (GetAsyncKeyState(key) & 0x8000) != 0;
        }
    }

    bool IsKeyDown(int key)
    {
        if (key < 0 || key >= 256)
            return false;

        return g_CurrentKeys[key];
    }

    bool IsKeyPressed(int key)
    {
        if (key < 0 || key >= 256)
            return false;

        return g_CurrentKeys[key] &&
            !g_PreviousKeys[key];
    }

    bool IsKeyReleased(int key)
    {
        if (key < 0 || key >= 256)
            return false;

        return !g_CurrentKeys[key] &&
            g_PreviousKeys[key];
    }

    void Shutdown()
    {
    }
}