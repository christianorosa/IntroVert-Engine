
#pragma once

#include "../../data/include/scene.h"
#include "../../data/include/virtualFileSystem.h"
#include "../../maths/include/Camera.h"
#include "../../window/include/thewindow.h"

namespace Game
{
    extern IntroVert::Camera* g_camera;
    extern Scene* scn;
    extern IntroVert::VirtualFileSystem* vfs;

    void Init();
    void Update(double deltaTime);
    void Render();
    void Shutdown();
}
