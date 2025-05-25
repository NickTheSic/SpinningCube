#include "GraphicsLib.h"
#include <stdio.h>

GRAPHICS_LIB_HAS_LOADED_FUNC(GraphicsHasLoaded)
{
    printf("Null Graphics Lib Has Loaded\n");
    return 1;
}

GRAPHICS_LIB_INITIALIZE_FUNC(InitializeGraphicsLibrary)
{
    printf("Null Graphics is initilaizing\n");
    return 1;
}

GRAPHICS_LIB_FREE_FUNC(FreeGraphicsLibrary)
{
    printf("Null Graphics Lib Has been freed\n");
}