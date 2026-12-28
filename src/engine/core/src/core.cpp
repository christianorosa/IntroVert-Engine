
#include "../include/core.h"

#include "../../window/include/thewindow.h"
#include "../../time/include/time.h"
#include "../../graphics/graphics.h"
#include "../../../editor/include/editor.h"
#include "../../input/include/input.h"
#include "../../../editor/gui/include/imguiLayer.h"

#include <windows.h>

namespace Core
{
    static bool g_Running = false;
    static int g_TargetFPS = 0;
    static double g_TargetFrameTime = 0.0;

    HINSTANCE* inst = nullptr;

    // ---------------------------------------------------------
    // Inicialización del motor
    // ---------------------------------------------------------

    bool Init(HINSTANCE* instance)
    {
        if (instance == nullptr || *instance == nullptr)
        {
            static HINSTANCE defaultInst = GetModuleHandleW(nullptr);
            instance = &defaultInst;
        }

        inst = instance;

        SetTargetFPS(144);

        g_Running = false;

        // 1. Crear la ventana Win32.
        if (!Window::Create(
                *inst,
                800,
                600,
                L"introVert Engine - by: Christian Orosa"))
        {
            OutputDebugStringA(
                "ERROR: no se pudo crear la ventana.\n");
            return false;
        }

        // 2. Inicializar el sistema de entrada.
        if (!Input::Init())
        {
            OutputDebugStringA(
                "ERROR: no se pudo inicializar Input.\n");

            Window::Destroy();
            return false;
        }

        // No capturar el ratón al iniciar el editor.
        // La captura se podrá activar posteriormente en modo juego.

        // 3. Inicializar el sistema de tiempo.
        Time::Init();

        // 4. Crear el contexto OpenGL y cargar GLAD.
        if (!Graphics::Init(Window::GetHandle()))
        {
            OutputDebugStringA(
                "ERROR: no se pudo inicializar Graphics.\n");

            Input::Shutdown();
            Graphics::Shutdown();
            Window::Destroy();
            return false;
        }

        // 5. Inicializar ImGui con el contexto OpenGL activo.
        if (!ImGuiLayer::Init())
        {
            OutputDebugStringA(
                "ERROR: no se pudo inicializar ImGui.\n");

            ImGuiLayer::Shutdown();
            Graphics::Shutdown();
            Input::Shutdown();
            Window::Destroy();
            return false;
        }

        if (!Editor::Init())
        {
            ImGuiLayer::Shutdown();
            Graphics::Shutdown();
            Input::Shutdown();
            Window::Destroy();
            return false;
        }

        g_Running = true;

        OutputDebugStringA(
            "Core: inicialización completada.\n");
        return true;
    }


    // ---------------------------------------------------------
    // Bucle principal
    // ---------------------------------------------------------

    void Run()
    {
        if (!g_Running)
        {
            OutputDebugStringA(
                "ERROR: Core::Run llamado sin inicialización correcta.\n");
            return;
        }

        while (g_Running)
        {
            // Procesar mensajes de Windows.
            Window::PollEvents();

            if (Window::ShouldClose())
            {
                g_Running = false;
                break;
            }

            // Actualizar entrada y tiempo.
            Input::Update();
            Time::Update();

            const double deltaTime = Time::DeltaTime();

            // Limpiar el framebuffer antes de dibujar la escena.
            Graphics::Clear(0.10f, 0.10f, 0.12f, 1.0f);

            // Iniciar un nuevo frame de ImGui.
            ImGuiLayer::BeginFrame();

            // Actualizar y dibujar el editor.
            Editor::Update(deltaTime);
            Editor::Render();

            // Dibujar la interfaz sobre la escena.
            ImGuiLayer::Render();

            // Presentar el framebuffer.
            Graphics::Display();
        }
    }


    // ---------------------------------------------------------
    // Cierre del motor
    // ---------------------------------------------------------

    void Shutdown()
    {
        g_Running = false;

        Editor::Shutdown();

        // ImGui debe cerrarse antes de destruir el contexto OpenGL.
        ImGuiLayer::Shutdown();

        Input::Shutdown();

        Graphics::Shutdown();

        Window::Destroy();

        OutputDebugStringA(
            "Core: motor cerrado.\n");
    }


    // ---------------------------------------------------------
    // Control de FPS
    // ---------------------------------------------------------

    void SetTargetFPS(int fps)
    {
        if (fps < 0)
        {
            fps = 0;
        }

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

