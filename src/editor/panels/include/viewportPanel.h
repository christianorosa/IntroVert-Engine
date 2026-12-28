#pragma once
namespace Editor
{
    struct EditorContext;
    namespace ViewportPanel
    {
        void Render(EditorContext& context);
        void Shutdown();
    }
}
