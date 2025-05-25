#include <stdio.h>
#include "GraphicsLib.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

PFN_GraphicsLibLoaded* GraphicsLibHasLoaded;
PFN_InitializeGraphicsLib* InitializeGraphicsLib;
PFN_FreeGraphicsLib* FreeGraphicsLib;

GRAPHICS_LIB_HAS_LOADED_FUNC(GraphicsHasLoadedStub)
{
    printf("Stub Graphics Has Loaded Func\n");
    return 1;
}
GRAPHICS_LIB_INITIALIZE_FUNC(InitializeGraphicsLibraryStub)
{
    printf("Stub Graphics Initialize Func\n");
    return 1;
}
GRAPHICS_LIB_FREE_FUNC(FreeGraphicsLibraryStub)
{
    printf("Stub Graphics Free Func\n");
}

void LoadGraphicsLib(const char* LibName)
{
    HMODULE GraphicsLib = LoadLibrary(LibName);

    PFN_GraphicsLibLoaded* LocalGraphicsLibHasLoaded;
    PFN_InitializeGraphicsLib* LocalInitializeGraphicsLib;
    PFN_FreeGraphicsLib* LocalFreeGraphicsLib;

    if (GraphicsLib == 0)
    {
        printf("Failed to load Graphics Lib\n");
        return;    
    }
    
    LocalGraphicsLibHasLoaded = (PFN_GraphicsLibLoaded*)GetProcAddress(GraphicsLib, "GraphicsHasLoaded");
    LocalInitializeGraphicsLib = (PFN_InitializeGraphicsLib*)GetProcAddress(GraphicsLib, "InitializeGraphicsLibrary");
    LocalFreeGraphicsLib = (PFN_FreeGraphicsLib*)GetProcAddress(GraphicsLib, "FreeGraphicsLibrary");

    if (LocalGraphicsLibHasLoaded)
    {
        GraphicsLibHasLoaded = LocalGraphicsLibHasLoaded;
    }
    else
    {
        printf("Failed to load function GraphicsLibHasLoaded\n");
    }

    if (LocalInitializeGraphicsLib)
    {
        InitializeGraphicsLib = LocalInitializeGraphicsLib;
    }
    else
    {
        printf("Failed to load function InitializeGraphicsLib\n");
    }

    if (LocalFreeGraphicsLib)
    {
        FreeGraphicsLib = LocalFreeGraphicsLib;
    }
    else
    {
        printf("Failed to load function FreeGraphicsLib\n");
    }
}

int main(int count, char** args)
{
    // Setup stubs and try loading initial library
    {
        GraphicsLibHasLoaded = GraphicsHasLoadedStub;
        InitializeGraphicsLib = InitializeGraphicsLibraryStub;
        FreeGraphicsLib = FreeGraphicsLibraryStub;

        if (count == 2)
        {
            LoadGraphicsLib(args[1]);
        }
        else
        {
            LoadGraphicsLib("NullGraphics.dll");
        }
    }

    InitializeGraphicsLib();

    if (GraphicsLibHasLoaded())
    {
        FreeGraphicsLib();
    }

    return 0;
}
