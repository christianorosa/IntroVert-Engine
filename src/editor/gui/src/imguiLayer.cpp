
#include "../include/imguiLayer.h"

#include <windows.h>
#include <../../../../blue-fruit/external/glad/include/glad/gl.h>
#include <cstdio>
#include "../../../../external/imgui/imgui.h"
#include <../../../../external/imgui/backends/imgui_impl_win32.h>
#include <../../../../external/imgui/backends/imgui_impl_opengl3.h>

#include "../../../engine/window/include/thewindow.h"

namespace ImGuiLayer
{
    static bool s_Initialized = false;
    static bool s_ShowDemo = true;

    bool Init()
    {
        if (s_Initialized)
            return true;

        OutputDebugStringA("ImGui: creando contexto...\n");

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        (void)io;

        ImGui::StyleColorsDark();

        HWND hwnd = Window::GetHandle();

        if (hwnd == nullptr)
        {
            OutputDebugStringA(
                "ImGui ERROR: HWND nulo.\n");

            ImGui::DestroyContext();
            return false;
        }

        OutputDebugStringA(
            "ImGui: inicializando backend Win32...\n");

        if (!ImGui_ImplWin32_Init(hwnd))
        {
            OutputDebugStringA(
                "ImGui ERROR: backend Win32.\n");

            ImGui::DestroyContext();
            return false;
        }

        OutputDebugStringA(
            "ImGui: inicializando backend OpenGL3...\n");


        const GLubyte* version = glGetString(GL_VERSION);

        if (version == nullptr)
        {
            OutputDebugStringA(
                "ERROR: No hay un contexto OpenGL activo.\n");
        }
        else
        {
            char message[256];

            sprintf_s(
                message,
                "OpenGL activo. Version: %s\n",
                reinterpret_cast<const char*>(version));

            OutputDebugStringA(message);
        }

        if (!ImGui_ImplOpenGL3_Init("#version 330"))
        {
            OutputDebugStringA(
                "ImGui ERROR: backend OpenGL3.\n");

            ImGui_ImplWin32_Shutdown();
            ImGui::DestroyContext();
            return false;
        }

        s_Initialized = true;

        OutputDebugStringA(
            "ImGui: inicialización correcta.\n");

        return true;
    }

    void BeginFrame()
    {
        if (!s_Initialized)
            return;

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
    }

    void Render()
    {
        if (!s_Initialized)
            return;

        if (s_ShowDemo)
            ImGui::ShowDemoWindow(&s_ShowDemo);

        ImGui::Render();

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData());
    }

    void Shutdown()
    {
        if (!s_Initialized)
            return;

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();

        s_Initialized = false;
    }
}
