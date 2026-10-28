#pragma once

#include "../../input/include/Input.h"
#include <windows.h>

namespace Core
{
    extern HINSTANCE* inst;

    void Init(HINSTANCE* instance);
    void Run();
    void Shutdown();


    void SetTargetFPS(int fps);
    int GetTargetFPS();

}
