#ifndef __GRAPHICS_LIB_H__
#define __GRAPHICS_LIB_H__

#define GRAPHICS_LIB_HAS_LOADED_FUNC(name) int name()
#define GRAPHICS_LIB_INITIALIZE_FUNC(name) int name()
#define GRAPHICS_LIB_FREE_FUNC(name) void name()

typedef GRAPHICS_LIB_HAS_LOADED_FUNC(PFN_GraphicsLibLoaded);
typedef GRAPHICS_LIB_INITIALIZE_FUNC(PFN_InitializeGraphicsLib);
typedef GRAPHICS_LIB_FREE_FUNC(PFN_FreeGraphicsLib);

#endif