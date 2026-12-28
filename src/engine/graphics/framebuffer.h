#pragma once
#include <glad/gl.h>
#include <functional>

namespace Graphics
{
    class Framebuffer
    {
    public:
        Framebuffer() = default;
        ~Framebuffer();
        Framebuffer(const Framebuffer&) = delete;
        Framebuffer& operator=(const Framebuffer&) = delete;

        bool Resize(int width, int height);
        void Destroy();
        bool Render(const std::function<void()>& drawScene) const;
        GLuint GetColorTexture() const { return m_color; }

    private:
        GLuint m_fbo = 0, m_color = 0, m_depth = 0;
        int m_width = 0, m_height = 0;
    };
}
