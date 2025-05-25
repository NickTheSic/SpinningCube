#include "GraphicsLib.h"
#include <stdio.h>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <GL/gl.h>

int init_gl(void);

GRAPHICS_LIB_HAS_LOADED_FUNC(GraphicsHasLoaded)
{
    printf("Open GL Graphics Lib Has Loaded\n");
    return 1;
}

GRAPHICS_LIB_INITIALIZE_FUNC(InitializeGraphicsLibrary)
{
    printf("Open GL Graphics Lib Has Initialized\n");
    return init_gl();
}

GRAPHICS_LIB_FREE_FUNC(FreeGraphicsLibrary)
{
    printf("Open GL Graphics Lib Has been freed\n");
}

int init_gl()
{
    return 0;
}