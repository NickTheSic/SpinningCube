#ifndef __GRAPHICS_LIB_H__
#define __GRAPHICS_LIB_H__

struct RenderData;

typedef int  (*PFN_GraphicsLibLoaded)();
PFN_GraphicsLibLoaded GraphicsLibHasLoaded;

typedef void (*PFN_RenderObject)(struct RenderData*);
PFN_RenderObject RenderObject;

#endif