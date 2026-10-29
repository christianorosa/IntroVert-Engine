
#pragma once

#include "../../data/include/scene.h"
#include "../../data/include/virtualFileSystem.h"
#include "../../maths/include/Camera.h"
#include "../../window/include/thewindow.h"

namespace Game
{
    extern bfp::Camera* g_camera;
    extern Scene* scn;
    extern bfp::VirtualFileSystem* vfs;

    void Init();
    void Update(double deltaTime);
    void Render();
    void Shutdown();
}
