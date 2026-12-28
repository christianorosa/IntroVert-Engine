#pragma once

#include "../../input/include/input.h"
#include <windows.h>

namespace Core
{
    extern HINSTANCE* inst;

    bool Init(HINSTANCE* instance);
    void Run();
    void Shutdown();


    void SetTargetFPS(int fps);
    int GetTargetFPS();

}

