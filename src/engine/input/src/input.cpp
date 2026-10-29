#include "../include/Input.h"

#include <windows.h>

namespace Input
{
    namespace
    {
        bool g_CurrentKeys[256] = {};
        bool g_PreviousKeys[256] = {};

        HWND g_MouseWindow = nullptr;
        bool g_MouseCaptured = false;

        int g_MouseDeltaX = 0;
        int g_MouseDeltaY = 0;

        bool GetClientCenter(POINT& center)
        {
            if (g_MouseWindow == nullptr ||
                !IsWindow(g_MouseWindow))
            {
                return false;
            }

            RECT rect{};

            if (!GetClientRect(g_MouseWindow, &rect))
                return false;

            center.x = (rect.left + rect.right) / 2;
            center.y = (rect.top + rect.bottom) / 2;

            return ClientToScreen(g_MouseWindow, &center) != 0;
        }

        bool ClipMouseToWindow()
        {
            if (g_MouseWindow == nullptr ||
                !IsWindow(g_MouseWindow))
            {
                return false;
            }

            RECT rect{};

            if (!GetClientRect(g_MouseWindow, &rect))
                return false;

            POINT topLeft{ rect.left, rect.top };
            POINT bottomRight{ rect.right, rect.bottom };

            if (!ClientToScreen(g_MouseWindow, &topLeft))
                return false;

            if (!ClientToScreen(g_MouseWindow, &bottomRight))
                return false;

            RECT screenRect{
                topLeft.x,
                topLeft.y,
                bottomRight.x,
                bottomRight.y
            };

            return ClipCursor(&screenRect) != 0;
        }
    }

    bool Init()
    {
        for (int key = 0; key < 256; ++key)
        {
            g_CurrentKeys[key] = false;
            g_PreviousKeys[key] = false;
        }

        g_MouseDeltaX = 0;
        g_MouseDeltaY = 0;

        g_MouseWindow = nullptr;
        g_MouseCaptured = false;

        return true;
    }

    void Update()
    {
        // Actualizar el teclado.
        for (int key = 0; key < 256; ++key)
        {
            g_PreviousKeys[key] = g_CurrentKeys[key];

            g_CurrentKeys[key] =
                (GetAsyncKeyState(key) & 0x8000) != 0;
        }

        // Reiniciar el desplazamiento de este fotograma.
        g_MouseDeltaX = 0;
        g_MouseDeltaY = 0;

        if (!g_MouseCaptured)
            return;

        if (g_MouseWindow == nullptr ||
            !IsWindow(g_MouseWindow))
        {
            SetMouseCapture(nullptr, false);
            return;
        }

        // No procesar el ratón si la ventana no tiene el foco.
        if (GetForegroundWindow() != g_MouseWindow)
            return;

        POINT center{};

        if (!GetClientCenter(center))
            return;

        POINT cursor{};

        if (!GetCursorPos(&cursor))
            return;

        g_MouseDeltaX = cursor.x - center.x;
        g_MouseDeltaY = cursor.y - center.y;

        // Recentrar el cursor.
        SetCursorPos(center.x, center.y);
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

    bool SetMouseCapture(HWND window, bool enabled)
    {
        if (enabled)
        {
            if (window == nullptr || !IsWindow(window))
                return false;

            // Evitar capturar repetidamente la misma ventana.
            if (g_MouseCaptured && g_MouseWindow == window)
                return true;

            if (g_MouseCaptured)
                SetMouseCapture(nullptr, false);

            g_MouseWindow = window;
            g_MouseCaptured = true;

            g_MouseDeltaX = 0;
            g_MouseDeltaY = 0;

            POINT center{};

            if (!GetClientCenter(center) ||
                !ClipMouseToWindow())
            {
                g_MouseCaptured = false;
                g_MouseWindow = nullptr;

                ClipCursor(nullptr);
                return false;
            }

            SetCursorPos(center.x, center.y);
            ShowCursor(FALSE);

            return true;
        }

        if (g_MouseCaptured)
            ShowCursor(TRUE);

        ClipCursor(nullptr);

        g_MouseCaptured = false;
        g_MouseWindow = nullptr;

        g_MouseDeltaX = 0;
        g_MouseDeltaY = 0;

        return true;
    }

    int GetMouseDeltaX()
    {
        return g_MouseDeltaX;
    }

    int GetMouseDeltaY()
    {
        return g_MouseDeltaY;
    }

    bool IsMouseCaptured()
    {
        return g_MouseCaptured;
    }

    void Shutdown()
    {
        SetMouseCapture(nullptr, false);
    }
}