#ifndef __GRAPHICS_LIB_H__
#define __GRAPHICS_LIB_H__

//Names to define:
//GraphicsHasLoaded
//InitializeGraphicsLibrary
//FreeGraphicsLibrary

typedef struct win32_window win32_window;

#define GRAPHICS_LIB_HAS_LOADED_FUNC(name) int name(void)
#define GRAPHICS_LIB_INITIALIZE_FUNC(name) int name(win32_window* const window)
#define GRAPHICS_LIB_FREE_FUNC(name) void name(void)
#define GRAPHICS_LIB_RENDER_FRAME(name) void name(void)

typedef GRAPHICS_LIB_HAS_LOADED_FUNC(PFN_GraphicsLibLoaded);
typedef GRAPHICS_LIB_INITIALIZE_FUNC(PFN_InitializeGraphicsLib);
typedef GRAPHICS_LIB_FREE_FUNC(PFN_FreeGraphicsLib);
typedef GRAPHICS_LIB_RENDER_FRAME(FN_GraphicsRenderFrame);

#endif