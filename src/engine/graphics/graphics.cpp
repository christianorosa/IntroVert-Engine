
#include "graphics.h"
#include <../../../../../blue-fruit/external/glad/include/glad/gl.h>

#include <windows.h>

// Bibliotecas de Windows necesarias para WGL y SwapBuffers.
#pragma comment(lib, "opengl32.lib")

namespace
{
    // ---------------------------------------------------------
    // Estado interno de Graphics
    // ---------------------------------------------------------

    HWND s_hwnd = nullptr;
    HDC s_hdc = nullptr;
    HGLRC s_glContext = nullptr;

    int s_width = 800;
    int s_height = 600;

    bool s_gladLoaded = false;

    GLuint s_shaderProgram = 0;
    GLuint s_vertexArray = 0;
    GLuint s_vertexBuffer = 0;

    // Constantes WGL para crear un contexto OpenGL moderno.
    constexpr int WGL_CONTEXT_MAJOR_VERSION_ARB_VALUE = 0x2091;
    constexpr int WGL_CONTEXT_MINOR_VERSION_ARB_VALUE = 0x2092;
    constexpr int WGL_CONTEXT_PROFILE_MASK_ARB_VALUE = 0x9126;
    constexpr int WGL_CONTEXT_CORE_PROFILE_BIT_ARB_VALUE = 0x00000001;

    using WglCreateContextAttribsARB =
        HGLRC(WINAPI*)(HDC, HGLRC, const int*);


    // ---------------------------------------------------------
    // Carga de funciones OpenGL mediante GLAD
    // ---------------------------------------------------------

    bool IsValidWglProc(PROC proc)
    {
        return proc != nullptr &&
            proc != reinterpret_cast<PROC>(1) &&
            proc != reinterpret_cast<PROC>(2) &&
            proc != reinterpret_cast<PROC>(3) &&
            proc != reinterpret_cast<PROC>(-1);
    }

    GLADapiproc LoadGLFunction(const char* name)
    {
        PROC proc = wglGetProcAddress(name);

        if (!IsValidWglProc(proc))
        {
            HMODULE module = GetModuleHandleW(L"opengl32.dll");

            if (module != nullptr)
            {
                proc = GetProcAddress(module, name);
            }
        }

        if (!IsValidWglProc(proc))
        {
            return nullptr;
        }

        return reinterpret_cast<GLADapiproc>(proc);
    }


    // ---------------------------------------------------------
    // Gestión del formato de píxel de la ventana
    // ---------------------------------------------------------

    bool SetPixelFormatForWindow(HDC hdc)
    {
        PIXELFORMATDESCRIPTOR pfd{};

        pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
        pfd.nVersion = 1;

        pfd.dwFlags =
            PFD_DRAW_TO_WINDOW |
            PFD_SUPPORT_OPENGL |
            PFD_DOUBLEBUFFER;

        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cDepthBits = 24;
        pfd.cStencilBits = 8;
        pfd.iLayerType = PFD_MAIN_PLANE;

        const int pixelFormat = ChoosePixelFormat(hdc, &pfd);

        if (pixelFormat == 0)
        {
            return false;
        }

        return SetPixelFormat(hdc, pixelFormat, &pfd) == TRUE;
    }


    // ---------------------------------------------------------
    // Shaders
    // ---------------------------------------------------------

    GLuint CompileShader(GLenum type, const char* source)
    {
        const GLuint shader = glCreateShader(type);

        if (shader == 0)
        {
            OutputDebugStringA(
                "ERROR: no se pudo crear el shader.\n"
            );

            return 0;
        }

        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;

        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (success != GL_TRUE)
        {
            char log[1024]{};

            glGetShaderInfoLog(
                shader,
                sizeof(log),
                nullptr,
                log
            );

            OutputDebugStringA(
                "ERROR al compilar shader:\n"
            );

            OutputDebugStringA(log);
            OutputDebugStringA("\n");

            glDeleteShader(shader);

            return 0;
        }

        return shader;
    }


    GLuint CreateTriangleProgram()
    {
        const char* vertexSource = R"(
            #version 330 core

            layout (location = 0) in vec2 aPosition;

            void main()
            {
                gl_Position = vec4(aPosition, 0.0, 1.0);
            }
        )";

        const char* fragmentSource = R"(
            #version 330 core

            out vec4 FragColor;

            void main()
            {
                FragColor = vec4(0.22, 0.84, 0.76, 1.0);
            }
        )";

        const GLuint vertexShader =
            CompileShader(GL_VERTEX_SHADER, vertexSource);

        if (vertexShader == 0)
        {
            return 0;
        }

        const GLuint fragmentShader =
            CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

        if (fragmentShader == 0)
        {
            glDeleteShader(vertexShader);
            return 0;
        }

        const GLuint program = glCreateProgram();

        if (program == 0)
        {
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return 0;
        }

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);

        glLinkProgram(program);

        GLint success = GL_FALSE;

        glGetProgramiv(program, GL_LINK_STATUS, &success);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        if (success != GL_TRUE)
        {
            char log[1024]{};

            glGetProgramInfoLog(
                program,
                sizeof(log),
                nullptr,
                log
            );

            OutputDebugStringA(
                "ERROR al enlazar el programa de shaders:\n"
            );

            OutputDebugStringA(log);
            OutputDebugStringA("\n");

            glDeleteProgram(program);

            return 0;
        }

        return program;
    }


    // ---------------------------------------------------------
    // Creación de la geometría del triángulo
    // ---------------------------------------------------------

    bool InitTriangle()
    {
        const float vertices[] =
        {
             0.0f,  0.65f,
            -0.65f, -0.55f,
             0.65f, -0.55f
        };

        s_shaderProgram = CreateTriangleProgram();

        if (s_shaderProgram == 0)
        {
            return false;
        }

        glGenVertexArrays(1, &s_vertexArray);
        glGenBuffers(1, &s_vertexBuffer);

        if (s_vertexArray == 0 || s_vertexBuffer == 0)
        {
            OutputDebugStringA(
                "ERROR: no se pudieron crear el VAO o el VBO.\n"
            );

            return false;
        }

        glBindVertexArray(s_vertexArray);

        glBindBuffer(GL_ARRAY_BUFFER, s_vertexBuffer);

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(vertices),
            vertices,
            GL_STATIC_DRAW
        );

        // Atributo 0: posición de cada vértice (X, Y).
        glVertexAttribPointer(
            0,
            2,
            GL_FLOAT,
            GL_FALSE,
            2 * sizeof(float),
            nullptr
        );

        glEnableVertexAttribArray(0);

        // Desvincular los objetos después de configurarlos.
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        return true;
    }


    // ---------------------------------------------------------
    // Liberación de los objetos de OpenGL
    // ---------------------------------------------------------

    void DestroyTriangleResources()
    {
        if (!s_gladLoaded)
        {
            return;
        }

        if (s_vertexBuffer != 0)
        {
            glDeleteBuffers(1, &s_vertexBuffer);
            s_vertexBuffer = 0;
        }

        if (s_vertexArray != 0)
        {
            glDeleteVertexArrays(1, &s_vertexArray);
            s_vertexArray = 0;
        }

        if (s_shaderProgram != 0)
        {
            glDeleteProgram(s_shaderProgram);
            s_shaderProgram = 0;
        }
    }


    void ReleaseResources()
    {
        // Activar el contexto propio antes de liberar recursos GPU.
        if (s_glContext != nullptr)
        {
            if (wglGetCurrentContext() != s_glContext)
            {
                if (!wglMakeCurrent(s_hdc, s_glContext))
                {
                    OutputDebugStringA(
                        "ERROR: no se pudo activar el contexto "
                        "para liberar recursos.\n"
                    );
                }
            }

            if (wglGetCurrentContext() == s_glContext)
            {
                DestroyTriangleResources();

                wglMakeCurrent(nullptr, nullptr);
            }

            wglDeleteContext(s_glContext);
            s_glContext = nullptr;
        }

        s_gladLoaded = false;

        if (s_hdc != nullptr && s_hwnd != nullptr)
        {
            ReleaseDC(s_hwnd, s_hdc);
        }

        s_hdc = nullptr;
        s_hwnd = nullptr;

        s_width = 800;
        s_height = 600;
    }
}


// =============================================================
// API pública de Graphics
// =============================================================

namespace Graphics
{
    // ---------------------------------------------------------
    // Inicialización
    // ---------------------------------------------------------

    bool Init(HWND hwnd)
    {
        if (hwnd == nullptr)
        {
            return false;
        }

        if (s_glContext != nullptr || s_hdc != nullptr)
        {
            Shutdown();
        }

        s_hwnd = hwnd;
        s_hdc = GetDC(hwnd);

        if (s_hdc == nullptr)
        {
            ReleaseResources();
            return false;
        }

        if (!SetPixelFormatForWindow(s_hdc))
        {
            OutputDebugStringA(
                "ERROR: no se pudo configurar el formato de píxel.\n"
            );

            ReleaseResources();
            return false;
        }

        // Crear un contexto temporal para obtener la función WGL
        // que permite crear un contexto OpenGL 3.3 Core.
        HGLRC temporaryContext = wglCreateContext(s_hdc);

        if (temporaryContext == nullptr)
        {
            OutputDebugStringA(
                "ERROR: no se pudo crear el contexto temporal.\n"
            );

            ReleaseResources();
            return false;
        }

        if (!wglMakeCurrent(s_hdc, temporaryContext))
        {
            wglDeleteContext(temporaryContext);
            ReleaseResources();
            return false;
        }

        const PROC createContextProc =
            wglGetProcAddress("wglCreateContextAttribsARB");

        if (!IsValidWglProc(createContextProc))
        {
            OutputDebugStringA(
                "ERROR: wglCreateContextAttribsARB no está disponible.\n"
            );

            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(temporaryContext);

            ReleaseResources();
            return false;
        }

        const auto createContext =
            reinterpret_cast<WglCreateContextAttribsARB>(
                createContextProc
                );

        const int contextAttributes[] =
        {
            WGL_CONTEXT_MAJOR_VERSION_ARB_VALUE, 3,
            WGL_CONTEXT_MINOR_VERSION_ARB_VALUE, 3,
            WGL_CONTEXT_PROFILE_MASK_ARB_VALUE,
            WGL_CONTEXT_CORE_PROFILE_BIT_ARB_VALUE,
            0
        };

        // El contexto temporal ya no es necesario.
        wglMakeCurrent(nullptr, nullptr);
        wglDeleteContext(temporaryContext);

        s_glContext = createContext(
            s_hdc,
            nullptr,
            contextAttributes
        );

        if (s_glContext == nullptr)
        {
            OutputDebugStringA(
                "ERROR: no se pudo crear el contexto OpenGL 3.3 Core.\n"
            );

            ReleaseResources();
            return false;
        }

        if (!wglMakeCurrent(s_hdc, s_glContext))
        {
            OutputDebugStringA(
                "ERROR: no se pudo activar el contexto OpenGL.\n"
            );

            ReleaseResources();
            return false;
        }

        // Cargar las funciones OpenGL con el contexto moderno activo.
        if (!gladLoadGL(LoadGLFunction))
        {
            OutputDebugStringA(
                "ERROR: GLAD no pudo cargar las funciones OpenGL.\n"
            );

            ReleaseResources();
            return false;
        }

        s_gladLoaded = true;

        // Obtener las dimensiones reales del área cliente.
        RECT clientRect{};

        if (GetClientRect(hwnd, &clientRect))
        {
            s_width = clientRect.right - clientRect.left;
            s_height = clientRect.bottom - clientRect.top;
        }

        if (s_width <= 0)
        {
            s_width = 800;
        }

        if (s_height <= 0)
        {
            s_height = 600;
        }

        glViewport(0, 0, s_width, s_height);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glClearDepth(1.0);

        // Crear el programa de shaders y la geometría.
        if (!InitTriangle())
        {
            OutputDebugStringA(
                "ERROR: no se pudo inicializar el triángulo.\n"
            );

            ReleaseResources();
            return false;
        }

        OutputDebugStringA(
            "OpenGL inicializado correctamente.\n"
        );

        return true;
    }


    // ---------------------------------------------------------
    // Redimensionamiento de la ventana
    // ---------------------------------------------------------

    void Resize(int width, int height)
    {
        if (width <= 0 || height <= 0)
        {
            return;
        }

        s_width = width;
        s_height = height;

        if (s_glContext == nullptr)
        {
            return;
        }

        if (wglGetCurrentContext() != s_glContext)
        {
            return;
        }

        glViewport(0, 0, s_width, s_height);
    }


    // ---------------------------------------------------------
    // Limpieza del framebuffer
    // ---------------------------------------------------------

    void Clear(
        float red,
        float green,
        float blue,
        float alpha
    )
    {
        if (s_glContext == nullptr)
        {
            return;
        }

        if (wglGetCurrentContext() != s_glContext)
        {
            return;
        }

        glClearColor(red, green, blue, alpha);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );
    }


    // ---------------------------------------------------------
    // Dibujar el triángulo
    // ---------------------------------------------------------

    void DrawTriangle()
    {
        if (s_glContext == nullptr ||
            wglGetCurrentContext() != s_glContext ||
            s_shaderProgram == 0 ||
            s_vertexArray == 0)
        {
            return;
        }

        glUseProgram(s_shaderProgram);

        glBindVertexArray(s_vertexArray);

        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);

        glUseProgram(0);
    }


    // ---------------------------------------------------------
    // Presentación del framebuffer
    // ---------------------------------------------------------

    void Display()
    {
        if (s_hdc == nullptr || s_glContext == nullptr)
        {
            return;
        }

        if (wglGetCurrentContext() != s_glContext)
        {
            return;
        }

        SwapBuffers(s_hdc);
    }


    // ---------------------------------------------------------
    // Cierre del renderizador
    // ---------------------------------------------------------

    void Shutdown()
    {
        ReleaseResources();
    }
}
