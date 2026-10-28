
#include "graphics.h"

namespace Graphics
{
    // ============================================================
    // Graphics state
    // ============================================================

    bfp::Vector3D vectorMatrix;
    bfp::Vector3D world;

    static HWND s_hwnd = nullptr;
    static HDC s_hdc = nullptr;

    static HDC s_backBufferDC = nullptr;
    static HBITMAP s_backBufferBitmap = nullptr;
    static HBITMAP s_oldBackBufferBitmap = nullptr;
    static void* s_backBufferPixels = nullptr;

    static int s_width = 800;
    static int s_height = 600;

    static BITMAPINFO s_bitmapInfo{};

    // ============================================================
    // Init
    // ============================================================

    bool Init(HWND hwnd)
    {
        if (hwnd == nullptr)
            return false;

        s_hwnd = hwnd;
        s_hdc = GetDC(hwnd);

        if (s_hdc == nullptr)
            return false;

        RECT rect{};
        GetClientRect(hwnd, &rect);

        s_width = rect.right - rect.left;
        s_height = rect.bottom - rect.top;

        if (s_width <= 0)
            s_width = 800;

        if (s_height <= 0)
            s_height = 600;

        s_backBufferDC = CreateCompatibleDC(s_hdc);

        if (s_backBufferDC == nullptr)
        {
            ReleaseDC(s_hwnd, s_hdc);
            s_hdc = nullptr;
            s_hwnd = nullptr;
            return false;
        }

        s_bitmapInfo = {};
        s_bitmapInfo.bmiHeader.biSize =
            sizeof(BITMAPINFOHEADER);
        s_bitmapInfo.bmiHeader.biWidth = s_width;
        s_bitmapInfo.bmiHeader.biHeight = -s_height;
        s_bitmapInfo.bmiHeader.biPlanes = 1;
        s_bitmapInfo.bmiHeader.biBitCount = 32;
        s_bitmapInfo.bmiHeader.biCompression = BI_RGB;

        s_backBufferBitmap = CreateDIBSection(
            s_hdc,
            &s_bitmapInfo,
            DIB_RGB_COLORS,
            &s_backBufferPixels,
            nullptr,
            0
        );

        if (s_backBufferBitmap == nullptr ||
            s_backBufferPixels == nullptr)
        {
            Shutdown();
            return false;
        }

        s_oldBackBufferBitmap = static_cast<HBITMAP>(
            SelectObject(s_backBufferDC, s_backBufferBitmap)
            );

        return true;
    }

    // ============================================================
    // Resize
    // ============================================================

    void Resize(int width, int height)
    {
        if (width <= 0 || height <= 0)
            return;

        s_width = width;
        s_height = height;

        if (s_backBufferBitmap != nullptr)
        {
            if (s_oldBackBufferBitmap != nullptr &&
                s_backBufferDC != nullptr)
            {
                SelectObject(
                    s_backBufferDC,
                    s_oldBackBufferBitmap
                );

                s_oldBackBufferBitmap = nullptr;
            }

            DeleteObject(s_backBufferBitmap);
            s_backBufferBitmap = nullptr;
            s_backBufferPixels = nullptr;
        }

        if (s_backBufferDC == nullptr || s_hdc == nullptr)
            return;

        s_bitmapInfo = {};
        s_bitmapInfo.bmiHeader.biSize =
            sizeof(BITMAPINFOHEADER);
        s_bitmapInfo.bmiHeader.biWidth = s_width;
        s_bitmapInfo.bmiHeader.biHeight = -s_height;
        s_bitmapInfo.bmiHeader.biPlanes = 1;
        s_bitmapInfo.bmiHeader.biBitCount = 32;
        s_bitmapInfo.bmiHeader.biCompression = BI_RGB;

        s_backBufferBitmap = CreateDIBSection(
            s_hdc,
            &s_bitmapInfo,
            DIB_RGB_COLORS,
            &s_backBufferPixels,
            nullptr,
            0
        );

        if (s_backBufferBitmap != nullptr)
        {
            s_oldBackBufferBitmap = static_cast<HBITMAP>(
                SelectObject(
                    s_backBufferDC,
                    s_backBufferBitmap
                )
                );
        }
    }

    // ============================================================
    // Color interpolation
    // ============================================================

    static unsigned char LerpByte(
        unsigned char a,
        unsigned char b,
        float t)
    {
        return static_cast<unsigned char>(
            a + (b - a) * t
            );
    }

    static COLORREF LerpColor(
        COLORREF a,
        COLORREF b,
        float t)
    {
        const unsigned char r =
            LerpByte(GetRValue(a), GetRValue(b), t);

        const unsigned char g =
            LerpByte(GetGValue(a), GetGValue(b), t);

        const unsigned char bValue =
            LerpByte(GetBValue(a), GetBValue(b), t);

        return RGB(r, g, bValue);
    }

    // ============================================================
    // Clear
    // ============================================================

    void Clear(
        color topLeft,
        color topRight,
        color bottomLeft,
        color bottomRight)
    {
        if (s_backBufferPixels == nullptr)
            return;

        auto* pixels =
            static_cast<unsigned int*>(s_backBufferPixels);

        for (int y = 0; y < s_height; ++y)
        {
            float v = 0.0f;

            if (s_height > 1)
            {
                v = static_cast<float>(y) /
                    static_cast<float>(s_height - 1);
            }

            const COLORREF left =
                LerpColor(topLeft, bottomLeft, v);

            const COLORREF right =
                LerpColor(topRight, bottomRight, v);

            for (int x = 0; x < s_width; ++x)
            {
                float u = 0.0f;

                if (s_width > 1)
                {
                    u = static_cast<float>(x) /
                        static_cast<float>(s_width - 1);
                }

                const COLORREF pixel =
                    LerpColor(left, right, u);

                pixels[y * s_width + x] = pixel;
            }
        }
    }

    // ============================================================
    // Camera
    // ============================================================

    void drawCamera(
        bfp::Camera& g_camera,
        const bfp::Matrix4x4& viewProjectionMatrix,
        color& drawColor)
    {
        (void)g_camera;
        (void)drawColor;

        vectorMatrix = bfp::Vector3D(0.0f, 0.0f, 0.0f);
        world = viewProjectionMatrix.VectorMatrixMultiply(
            vectorMatrix
        );

        int screenX = 0;
        int screenY = 0;

        if (!ProjectPoint(world, screenX, screenY))
            return;
    }

    // ============================================================
    // DrawRect
    // ============================================================

    void DrawRect(
        int x,
        int y,
        int width,
        int height,
        color& drawColor)
    {
        if (s_backBufferDC == nullptr)
            return;

        RECT rect{
            x,
            y,
            x + width,
            y + height
        };

        HBRUSH brush = CreateSolidBrush(drawColor);

        if (brush == nullptr)
            return;

        FillRect(s_backBufferDC, &rect, brush);
        DeleteObject(brush);
    }

    // ============================================================
    // DrawLine
    // ============================================================

    void DrawLine(
        int x1,
        int y1,
        int x2,
        int y2,
        color& drawColor)
    {
        if (s_backBufferDC == nullptr)
            return;

        HPEN pen = CreatePen(PS_SOLID, 1, drawColor);

        if (pen == nullptr)
            return;

        HGDIOBJ oldPen = SelectObject(s_backBufferDC, pen);

        MoveToEx(s_backBufferDC, x1, y1, nullptr);
        LineTo(s_backBufferDC, x2, y2);

        SelectObject(s_backBufferDC, oldPen);
        DeleteObject(pen);
    }

    // ============================================================
    // DrawCircle
    // ============================================================

    void DrawCircle(
        const bfp::Vector3D& position,
        int radius,
        const bfp::Matrix4x4& transform,
        color& drawColor)
    {
        if (s_backBufferDC == nullptr || radius <= 0)
            return;

        const bfp::Vector3D transformedPosition =
            transform.VectorMatrixMultiply(position);

        int screenX = 0;
        int screenY = 0;

        if (!ProjectPoint(
            transformedPosition,
            screenX,
            screenY))
        {
            return;
        }

        HBRUSH brush = CreateSolidBrush(drawColor);

        if (brush == nullptr)
            return;

        HGDIOBJ oldBrush =
            SelectObject(s_backBufferDC, brush);

        Ellipse(
            s_backBufferDC,
            screenX - radius,
            screenY - radius,
            screenX + radius,
            screenY + radius
        );

        SelectObject(s_backBufferDC, oldBrush);
        DeleteObject(brush);
    }

    // ============================================================
    // ProjectPoint
    // ============================================================

    bool ProjectPoint(
        const bfp::Vector3D& point,
        int& screenX,
        int& screenY)
    {
        if (point.z <= 0.0f)
            return false;

        constexpr float focalLength = 400.0f;

        screenX = static_cast<int>(
            (point.x / point.z) * focalLength +
            static_cast<float>(s_width) * 0.5f
            );

        screenY = static_cast<int>(
            -(point.y / point.z) * focalLength +
            static_cast<float>(s_height) * 0.5f
            );

        return true;
    }

    // ============================================================
    // Project
    // ============================================================

    bfp::Vector2D Project(
        const bfp::Vector3D& position)
    {
        constexpr float focalLength = 400.0f;

        if (position.z <= 0.01f)
            return { 0.0f, 0.0f };

        const float x =
            (position.x * focalLength) / position.z;

        const float y =
            (position.y * focalLength) / position.z;

        return {
            static_cast<float>(s_width) * 0.5f + x,
            static_cast<float>(s_height) * 0.5f - y
        };
    }

    // ============================================================
    // DrawCube
    // ============================================================

    void DrawCube(
        const bfp::Matrix4x4& transform,
        const bfp::Matrix4x4& viewMatrix,
        color& drawColor)
    {
        if (s_backBufferDC == nullptr)
            return;

        bfp::Vector3D vertices[8] =
        {
            bfp::Vector3D(-0.5f, -0.5f, -0.5f),
            bfp::Vector3D(0.5f, -0.5f, -0.5f),
            bfp::Vector3D(0.5f,  0.5f, -0.5f),
            bfp::Vector3D(-0.5f,  0.5f, -0.5f),

            bfp::Vector3D(-0.5f, -0.5f,  0.5f),
            bfp::Vector3D(0.5f, -0.5f,  0.5f),
            bfp::Vector3D(0.5f,  0.5f,  0.5f),
            bfp::Vector3D(-0.5f,  0.5f,  0.5f)
        };

        int sx[8]{};
        int sy[8]{};

        for (int i = 0; i < 8; ++i)
        {
            // 1. Coordenadas locales -> coordenadas del mundo.
            const bfp::Vector3D worldPosition =
                transform.VectorMatrixMultiply(vertices[i]);

            // 2. Coordenadas del mundo -> espacio de cámara.
            const bfp::Vector3D cameraPosition =
                viewMatrix.VectorMatrixMultiply(worldPosition);

            // 3. Espacio de cámara -> coordenadas de pantalla.
            if (!ProjectPoint(
                cameraPosition,
                sx[i],
                sy[i]))
            {
                return;
            }
        }

        // Cara posterior
        DrawLine(sx[0], sy[0], sx[1], sy[1], drawColor);
        DrawLine(sx[1], sy[1], sx[2], sy[2], drawColor);
        DrawLine(sx[2], sy[2], sx[3], sy[3], drawColor);
        DrawLine(sx[3], sy[3], sx[0], sy[0], drawColor);

        // Cara frontal
        DrawLine(sx[4], sy[4], sx[5], sy[5], drawColor);
        DrawLine(sx[5], sy[5], sx[6], sy[6], drawColor);
        DrawLine(sx[6], sy[6], sx[7], sy[7], drawColor);
        DrawLine(sx[7], sy[7], sx[4], sy[4], drawColor);

        // Aristas de conexión
        DrawLine(sx[0], sy[0], sx[4], sy[4], drawColor);
        DrawLine(sx[1], sy[1], sx[5], sy[5], drawColor);
        DrawLine(sx[2], sy[2], sx[6], sy[6], drawColor);
        DrawLine(sx[3], sy[3], sx[7], sy[7], drawColor);
    }

    // ============================================================
    // Display
    // ============================================================

    void Display()
    {
        if (s_hdc == nullptr || s_backBufferDC == nullptr)
            return;

        BitBlt(
            s_hdc,
            0,
            0,
            s_width,
            s_height,
            s_backBufferDC,
            0,
            0,
            SRCCOPY
        );
    }

    // ============================================================
    // Shutdown
    // ============================================================

    void Shutdown()
    {
        if (s_backBufferDC != nullptr &&
            s_oldBackBufferBitmap != nullptr)
        {
            SelectObject(
                s_backBufferDC,
                s_oldBackBufferBitmap
            );

            s_oldBackBufferBitmap = nullptr;
        }

        if (s_backBufferBitmap != nullptr)
        {
            DeleteObject(s_backBufferBitmap);
            s_backBufferBitmap = nullptr;
            s_backBufferPixels = nullptr;
        }

        if (s_backBufferDC != nullptr)
        {
            DeleteDC(s_backBufferDC);
            s_backBufferDC = nullptr;
        }

        if (s_hdc != nullptr)
        {
            ReleaseDC(s_hwnd, s_hdc);
            s_hdc = nullptr;
        }

        s_hwnd = nullptr;
        s_width = 800;
        s_height = 600;
    }

    // ============================================================
    // Color
    // ============================================================

    color Color::paint(
        unsigned char red,
        unsigned char green,
        unsigned char blue)
    {
        return RGB(red, green, blue);
    }
}
