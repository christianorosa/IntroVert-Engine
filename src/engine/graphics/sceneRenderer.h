#pragma once
#include "../data/include/scene.h"

namespace Graphics::SceneRenderer
{
    bool Init();
    void Render(const Scene& scene, const IntroVert::Matrix4x4& view,
        const IntroVert::Matrix4x4& projection);
    void Shutdown();
}
