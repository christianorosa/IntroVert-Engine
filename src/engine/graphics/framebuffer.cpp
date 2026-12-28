#include "framebuffer.h"
#include "graphics.h"

namespace Graphics
{
    Framebuffer::~Framebuffer() { Destroy(); }

    void Framebuffer::Destroy()
    {
        if (m_depth) glDeleteRenderbuffers(1, &m_depth);
        if (m_color) glDeleteTextures(1, &m_color);
        if (m_fbo) glDeleteFramebuffers(1, &m_fbo);
        m_fbo = m_color = m_depth = 0;
        m_width = m_height = 0;
    }

    bool Framebuffer::Resize(int width, int height)
    {
        if (width <= 0 || height <= 0) return false;
        if (m_fbo && width == m_width && height == m_height) return true;
        GLint maxTexture = 0, maxRenderbuffer = 0;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTexture);
        glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxRenderbuffer);
        if (width > maxTexture || height > maxTexture ||
            width > maxRenderbuffer || height > maxRenderbuffer) return false;

        GLint draw = 0, read = 0, texture = 0, renderbuffer = 0;
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &draw);
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &read);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture);
        glGetIntegerv(GL_RENDERBUFFER_BINDING, &renderbuffer);

        GLuint fbo = 0, color = 0, depth = 0;
        glGenFramebuffers(1, &fbo);
        glGenTextures(1, &color);
        glGenRenderbuffers(1, &depth);
        bool complete = false;
        if (fbo && color && depth)
        {
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
            glBindTexture(GL_TEXTURE_2D, color);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
                GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                GL_TEXTURE_2D, color, 0);
            glBindRenderbuffer(GL_RENDERBUFFER, depth);
            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                GL_RENDERBUFFER, depth);
            complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        }
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, draw);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, read);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBindRenderbuffer(GL_RENDERBUFFER, renderbuffer);
        if (!complete)
        {
            if (depth) glDeleteRenderbuffers(1, &depth);
            if (color) glDeleteTextures(1, &color);
            if (fbo) glDeleteFramebuffers(1, &fbo);
            return false;
        }
        Destroy();
        m_fbo = fbo; m_color = color; m_depth = depth;
        m_width = width; m_height = height;
        return true;
    }

    bool Framebuffer::Render(const std::function<void()>& drawScene) const
    {
        if (!m_fbo) return false;
        GLint draw = 0, viewport[4];
        GLfloat clear[4];
        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &draw);
        glGetIntegerv(GL_VIEWPORT, viewport);
        glGetFloatv(GL_COLOR_CLEAR_VALUE, clear);
        const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
        glDisable(GL_SCISSOR_TEST);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_fbo);
        glViewport(0, 0, m_width, m_height);
        Graphics::Clear(0.035f, 0.055f, 0.04f, 1.0f);
        drawScene();
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, draw);
        glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
        glClearColor(clear[0], clear[1], clear[2], clear[3]);
        if (scissor) glEnable(GL_SCISSOR_TEST);
        return true;
    }
}
