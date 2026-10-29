#include "../include/core.h"

#include "../../window/include/thewindow.h"
#include "../../time/include/time.h"
#include "../../graphics/graphics.h"
#include "../../game/include/game.h"
#include "../../input/include/Input.h"

#include <windows.h>

namespace Core
{
    static bool g_Running = true;
    static int g_TargetFPS = 0;
    static double g_TargetFrameTime = 0.0;

    HINSTANCE* inst = nullptr;

    void Init(HINSTANCE* instance)
    {
        if (instance == nullptr || *instance == nullptr)
        {
            static HINSTANCE defaultInst =
                GetModuleHandle(nullptr);

            instance = &defaultInst;
        }

        inst = instance;
        SetTargetFPS(144);

        if (!Window::Create(
            *inst,
            800,
            600,
            L"Destruction system by objects and time"))
        {
            g_Running = false;
            return;
        }

        if (!Input::Init())
        {
            g_Running = false;
            Window::Destroy();
            return;
        }

        if (!Input::SetMouseCapture(
            Window::GetHandle(),
            true))
        {
            OutputDebugStringA(
                "AVISO: no se pudo capturar el raton.\n"
            );
        }

        Time::Init();

        if (!Graphics::Init(Window::GetHandle()))
        {
            g_Running = false;
            Input::Shutdown();
            Window::Destroy();
            return;
        }

        g_Running = true;
    }


    void Run()
    {
        while (g_Running)
        {
            Window::PollEvents();

            if (Window::ShouldClose())
            {
                g_Running = false;
                break;
            }

            Input::Update();
            Time::Update();

            const double deltaTime = Time::DeltaTime();

            Game::Update(deltaTime);

            // Limpiar el framebuffer antes de dibujar el juego.
            //Graphics::Clear(0.04f, 0.04f, 0.06f, 1.0f);

            // Renderizar la escena.
            Game::Render();

            // Presentar el framebuffer en la ventana.
            Graphics::Display();
        }
    }


    void Shutdown()
    {
        Input::Shutdown();
        Graphics::Shutdown();
        Window::Destroy();
    }

    void SetTargetFPS(int fps)
    {
        if (fps < 0)
            fps = 0;

        g_TargetFPS = fps;

        g_TargetFrameTime =
            (g_TargetFPS > 0)
            ? 1.0 / static_cast<double>(g_TargetFPS)
            : 0.0;
    }

    int GetTargetFPS()
    {
        return g_TargetFPS;
    }
}