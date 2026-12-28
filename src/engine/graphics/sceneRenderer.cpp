#include "sceneRenderer.h"
#include <glad/gl.h>
#include <windows.h>

namespace
{
    GLuint program = 0, vao = 0, vbo = 0;
    GLuint gridVAO = 0, gridVBO = 0;
    GLint gridCount = 0;
    GLint mvpLocation = -1, colorLocation = -1;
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


    GLuint CreateCubeProgram()
    {
        const char* vertexSource = R"(
            #version 330 core

            layout (location = 0) in vec3 aPosition;
            layout (location = 1) in float aShade;
            uniform mat4 uMVP;
            out float vShade;

            void main()
            {
                gl_Position = uMVP * vec4(aPosition, 1.0);
                vShade = aShade;
            }
        )";

        const char* fragmentSource = R"(
            #version 330 core

            out vec4 FragColor;
            in float vShade;
            uniform vec3 uColor;

            void main()
            {
                FragColor = vec4(uColor * vShade, 1.0);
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



}

namespace Graphics::SceneRenderer
{
    bool Init()
    {
        if (program) return true;
        const float vertices[] = {
        -0.50f, -0.50f, 0.50f, 1.00f,
        0.50f, -0.50f, 0.50f, 1.00f,
        0.50f, 0.50f, 0.50f, 1.00f,
        -0.50f, -0.50f, 0.50f, 1.00f,
        0.50f, 0.50f, 0.50f, 1.00f,
        -0.50f, 0.50f, 0.50f, 1.00f,
        0.50f, -0.50f, -0.50f, 0.65f,
        -0.50f, -0.50f, -0.50f, 0.65f,
        -0.50f, 0.50f, -0.50f, 0.65f,
        0.50f, -0.50f, -0.50f, 0.65f,
        -0.50f, 0.50f, -0.50f, 0.65f,
        0.50f, 0.50f, -0.50f, 0.65f,
        0.50f, -0.50f, 0.50f, 0.80f,
        0.50f, -0.50f, -0.50f, 0.80f,
        0.50f, 0.50f, -0.50f, 0.80f,
        0.50f, -0.50f, 0.50f, 0.80f,
        0.50f, 0.50f, -0.50f, 0.80f,
        0.50f, 0.50f, 0.50f, 0.80f,
        -0.50f, -0.50f, -0.50f, 0.55f,
        -0.50f, -0.50f, 0.50f, 0.55f,
        -0.50f, 0.50f, 0.50f, 0.55f,
        -0.50f, -0.50f, -0.50f, 0.55f,
        -0.50f, 0.50f, 0.50f, 0.55f,
        -0.50f, 0.50f, -0.50f, 0.55f,
        -0.50f, 0.50f, 0.50f, 0.90f,
        0.50f, 0.50f, 0.50f, 0.90f,
        0.50f, 0.50f, -0.50f, 0.90f,
        -0.50f, 0.50f, 0.50f, 0.90f,
        0.50f, 0.50f, -0.50f, 0.90f,
        -0.50f, 0.50f, -0.50f, 0.90f,
        -0.50f, -0.50f, -0.50f, 0.45f,
        0.50f, -0.50f, -0.50f, 0.45f,
        0.50f, -0.50f, 0.50f, 0.45f,
        -0.50f, -0.50f, -0.50f, 0.45f,
        0.50f, -0.50f, 0.50f, 0.45f,
        -0.50f, -0.50f, 0.50f, 0.45f
        };
        program = CreateCubeProgram();
        if (!program) return false;
        mvpLocation = glGetUniformLocation(program, "uMVP");
        colorLocation = glGetUniformLocation(program, "uColor");
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        if (!vao || !vbo || mvpLocation < 0 || colorLocation < 0)
        {
            Shutdown();
            return false;
        }
        GLint oldVAO = 0, oldBuffer = 0;
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &oldVAO);
        glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &oldBuffer);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
            reinterpret_cast<const void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(oldVAO);
        glBindBuffer(GL_ARRAY_BUFFER, oldBuffer);
        // Position and shade use the same vertex format as the cube.
        float lines[ (40 * 4 + 6) * 4 ]{};
        int count = 0;
        const auto vertex = [&](float x, float y, float z)
        {
            lines[count++] = x; lines[count++] = y;
            lines[count++] = z; lines[count++] = 1.0f;
        };
        for (int i = -10; i <= 10; ++i)
        {
            if (i == 0) continue;
            const float p = static_cast<float>(i);
            vertex(p, 0, -10); vertex(p, 0, 10);
            vertex(-10, 0, p); vertex(10, 0, p);
        }
        gridCount = count / 4;
        vertex(-10, 0, 0); vertex(10, 0, 0);
        vertex(0, 0, 0); vertex(0, 10, 0);
        vertex(0, 0, -10); vertex(0, 0, 10);
        glGenVertexArrays(1, &gridVAO);
        glGenBuffers(1, &gridVBO);
        if (!gridVAO || !gridVBO) { Shutdown(); return false; }
        glBindVertexArray(gridVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gridVBO);
        glBufferData(GL_ARRAY_BUFFER, count * sizeof(float), lines, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
            reinterpret_cast<const void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(oldVAO);
        glBindBuffer(GL_ARRAY_BUFFER, oldBuffer);
        return true;
    }

    void Render(const Scene& scene, const IntroVert::Matrix4x4& view,
        const IntroVert::Matrix4x4& projection)
    {
        if (!program) return;
        GLint oldProgram = 0, oldVAO = 0;
        glGetIntegerv(GL_CURRENT_PROGRAM, &oldProgram);
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &oldVAO);
        const GLboolean cull = glIsEnabled(GL_CULL_FACE);
        glDisable(GL_CULL_FACE);
        glUseProgram(program);
        glBindVertexArray(vao);
        IntroVert::Matrix4x4 vp;
        vp.Multiple(projection, view);
        for (const auto& object : scene.objects)
        {
            if (object.type != SceneObjectType::Cube) continue;
            IntroVert::Matrix4x4 mvp;
            mvp.Multiple(vp, object.transform.GetMatrix());
            glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, mvp.matrix);
            glUniform3f(colorLocation, object.color.r / 255.0f,
                object.color.g / 255.0f, object.color.b / 255.0f);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        glBindVertexArray(oldVAO);
        glUseProgram(oldProgram);
        if (cull) glEnable(GL_CULL_FACE);
    }

    void RenderGrid(const IntroVert::Matrix4x4& view,
        const IntroVert::Matrix4x4& projection, bool grid, bool axes)
    {
        if (!program || !gridVAO || (!grid && !axes)) return;
        GLint oldProgram = 0, oldVAO = 0;
        glGetIntegerv(GL_CURRENT_PROGRAM, &oldProgram);
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &oldVAO);
        glUseProgram(program);
        glBindVertexArray(gridVAO);
        IntroVert::Matrix4x4 vp;
        vp.Multiple(projection, view);
        glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, vp.matrix);
        if (grid)
        {
            glUniform3f(colorLocation, 0.16f, 0.30f, 0.20f);
            glDrawArrays(GL_LINES, 0, gridCount);
        }
        if (axes)
        {
            glUniform3f(colorLocation, 0.85f, 0.22f, 0.22f);
            glDrawArrays(GL_LINES, gridCount, 2);
            glUniform3f(colorLocation, 0.22f, 0.85f, 0.35f);
            glDrawArrays(GL_LINES, gridCount + 2, 2);
            glUniform3f(colorLocation, 0.25f, 0.48f, 0.95f);
            glDrawArrays(GL_LINES, gridCount + 4, 2);
        }
        glBindVertexArray(oldVAO);
        glUseProgram(oldProgram);
    }

    void Shutdown()
    {
        if (gridVBO) glDeleteBuffers(1, &gridVBO);
        if (gridVAO) glDeleteVertexArrays(1, &gridVAO);
        gridVBO = gridVAO = 0;
        gridCount = 0;
        if (vbo) glDeleteBuffers(1, &vbo);
        if (vao) glDeleteVertexArrays(1, &vao);
        if (program) glDeleteProgram(program);
        vbo = vao = program = 0;
        mvpLocation = colorLocation = -1;
    }
}
