#include "../../engine/core/include/core.h"

int main()
{
    HINSTANCE instance = GetModuleHandleW(nullptr);
    if (!Core::Init(&instance))
        return 1;

    Core::Run();
    Core::Shutdown();
    return 0;
}
