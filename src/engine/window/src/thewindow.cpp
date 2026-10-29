
#include <windows.h>
#include "../include/thewindow.h"
#include "../../graphics/graphics.h"
#include <../../../../blue-fruit/external/imgui/imgui.h>
#include <../../../../blue-fruit/external/imgui/backends/imgui_impl_win32.h>

// Declaración en el ámbito global.
// No debe estar dentro de namespace Window.
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND hWnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
);

namespace Window
{
    static HWND s_hwnd = nullptr;
    static HINSTANCE s_instance = nullptr;
    static bool s_shouldClose = false;

    // ------------------------------------------------------------
    // Procedimiento de ventana
    // ------------------------------------------------------------
    LRESULT CALLBACK WindowProc(
        HWND hWnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam)
    {
        // Reenviar los mensajes a ImGui cuando exista un contexto.
        if (ImGui::GetCurrentContext() != nullptr)
        {
            if (ImGui_ImplWin32_WndProcHandler(
                hWnd, msg, wParam, lParam))
            {
                return TRUE;
            }
        }

        switch (msg)
        {
        case WM_SIZE:
        {
            if (wParam != SIZE_MINIMIZED)
            {
                const int width = LOWORD(lParam);
                const int height = HIWORD(lParam);

                Graphics::Resize(width, height);
            }

            return 0;
        }

        case WM_ERASEBKGND:
        {
            // OpenGL se encarga de limpiar el framebuffer.
            return 1;
        }

        case WM_CLOSE:
        {
            s_shouldClose = true;
            DestroyWindow(hWnd);
            return 0;
        }

        case WM_DESTROY:
        {
            s_shouldClose = true;
            s_hwnd = nullptr;
            PostQuitMessage(0);
            return 0;
        }

        default:
            return DefWindowProcW(
                hWnd,
                msg,
                wParam,
                lParam);
        }
    }

    // ------------------------------------------------------------
    // Crear ventana
    // ------------------------------------------------------------
    bool Create(
        HINSTANCE instance,
        int width,
        int height,
        const wchar_t* title)
    {
        s_instance = instance;
        s_shouldClose = false;

        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.style = CS_OWNDC;
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = s_instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = L"BlueFruitWindowClass";

        if (!RegisterClassExW(&wc))
        {
            if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            {
                return false;
            }
        }

        RECT rect = { 0, 0, width, height };

        AdjustWindowRect(
            &rect,
            WS_OVERLAPPEDWINDOW,
            FALSE);

        s_hwnd = CreateWindowExW(
            0,
            wc.lpszClassName,
            title,
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            rect.right - rect.left,
            rect.bottom - rect.top,
            nullptr,
            nullptr,
            s_instance,
            nullptr);

        if (s_hwnd == nullptr)
        {
            return false;
        }

        ShowWindow(s_hwnd, SW_SHOW);
        UpdateWindow(s_hwnd);

        return true;
    }

    // ------------------------------------------------------------
    // Procesar eventos
    // ------------------------------------------------------------
    void PollEvents()
    {
        MSG msg = {};

        while (PeekMessageW(
            &msg,
            nullptr,
            0,
            0,
            PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                s_shouldClose = true;
                continue;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    // ------------------------------------------------------------
    // Consultar estado
    // ------------------------------------------------------------
    bool ShouldClose()
    {
        return s_shouldClose;
    }

    HWND GetHandle()
    {
        return s_hwnd;
    }

    // ------------------------------------------------------------
    // Destruir ventana
    // ------------------------------------------------------------
    void Destroy()
    {
        if (s_hwnd != nullptr)
        {
            DestroyWindow(s_hwnd);
            s_hwnd = nullptr;
        }

        s_shouldClose = true;

        if (s_instance != nullptr)
        {
            UnregisterClassW(
                L"BlueFruitWindowClass",
                s_instance);

            s_instance = nullptr;
        }
    }
}