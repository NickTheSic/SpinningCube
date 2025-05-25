#include <stdio.h>
#include "GraphicsLib.h"

GRAPHICS_LIB_HAS_LOADED_FUNC(_NullGraphicsLibHasLoaded)
{
    printf("Null Graphics Lib Has Loaded\n");
    return 1;
}

GRAPHICS_LIB_INITIALIZE_FUNC(_NullInitializeGraphicsLibrary)
{
    printf("Null Graphics is initilaizing\n");
    return 1;
}

GRAPHICS_LIB_FREE_FUNC(_NullFreeGraphicsLibrary)
{
    printf("Null Graphics Lib Has been freed\n");
}

PFN_GraphicsLibLoaded* GraphicsLibHasLoaded;
PFN_InitializeGraphicsLib* InitializeGraphicsLib;
PFN_FreeGraphicsLib* FreeGraphicsLib;

void InitializeNullGraphics()
{
    GraphicsLibHasLoaded = _NullGraphicsLibHasLoaded;
    InitializeGraphicsLib = _NullInitializeGraphicsLibrary;
    FreeGraphicsLib = _NullFreeGraphicsLibrary;
}

int main()
{
    InitializeNullGraphics();

    _NullInitializeGraphicsLibrary();

    if (GraphicsLibHasLoaded())
    {
        FreeGraphicsLib();
    }

    return 0;
}
