
#include "../include/thewindow.h"
#include "../../graphics/graphics.h"

namespace Window
{
    static HWND s_hwnd = nullptr;
    static bool s_running = true;

    LRESULT CALLBACK WindowProc(
        HWND hwnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam)
    {
        switch (msg)
        {
        case WM_SIZE:
        {
            const int width = LOWORD(lParam);
            const int height = HIWORD(lParam);

            if (width > 0 && height > 0)
                Graphics::Resize(width, height);

            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_CLOSE:
            s_running = false;
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            s_hwnd = nullptr;
            s_running = false;
            PostQuitMessage(0);
            return 0;
        }

        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    bool Create(
        HINSTANCE instance,
        int width,
        int height,
        const wchar_t* title)
    {
        s_running = true;

        WNDCLASSW wc = {};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = instance;
        wc.lpszClassName = L"MyWindowClass";
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

        if (!RegisterClassW(&wc))
        {
            if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
                return false;
        }

        s_hwnd = CreateWindowExW(
            0,
            wc.lpszClassName,
            title,
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            width,
            height,
            nullptr,
            nullptr,
            instance,
            nullptr
        );

        if (s_hwnd == nullptr)
            return false;

        ShowWindow(s_hwnd, SW_SHOW);
        UpdateWindow(s_hwnd);

        return true;
    }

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
                s_running = false;
                continue;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    bool ShouldClose()
    {
        return !s_running;
    }

    void Destroy()
    {
        if (s_hwnd != nullptr)
        {
            HWND hwnd = s_hwnd;
            DestroyWindow(hwnd);
            s_hwnd = nullptr;
        }

        s_running = false;
    }

    HWND GetHandle()
    {
        return s_hwnd;
    }
}
