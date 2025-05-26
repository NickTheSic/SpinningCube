#include "GraphicsLib.h"
#include "nlDebug.h"

GRAPHICS_LIB_HAS_LOADED_FUNC(GraphicsHasLoaded)
{
    return 1;
}

GRAPHICS_LIB_INITIALIZE_FUNC(InitializeGraphicsLibrary)
{
    (void)window;
    printf("Null Graphics is initilaizing\n");
    return 1;
}

GRAPHICS_LIB_FREE_FUNC(FreeGraphicsLibrary)
{
    printf("Null Graphics Lib Has been freed\n");
}

GRAPHICS_LIB_RENDER_FRAME(GraphicsRenderFrame)
{
    
}
