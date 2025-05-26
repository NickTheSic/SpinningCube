#include <stdio.h>
#include "GraphicsLib.h"
#include <stdlib.h>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

struct win32_window
{
    HWND  window;
    HDC   device;
    //HGLRC context; // Move to GL specific code

    int running;
    //explicit padding (pointers are 8 bits, int is 4)
    char pad[4];
};
static win32_window g_window;

PFN_GraphicsLibLoaded* GraphicsLibHasLoaded;
PFN_InitializeGraphicsLib* InitializeGraphicsLib;
PFN_FreeGraphicsLib* FreeGraphicsLib;
FN_GraphicsRenderFrame* GraphicsRenderFrame;

GRAPHICS_LIB_HAS_LOADED_FUNC(GraphicsHasLoadedStub)
{
    printf("Stub Graphics Has Loaded Func\n");
    return 1;
}
GRAPHICS_LIB_INITIALIZE_FUNC(InitializeGraphicsLibraryStub)
{
    (void)window;

    printf("Stub Graphics Initialize Func\n");
    return 1;
}
GRAPHICS_LIB_FREE_FUNC(FreeGraphicsLibraryStub)
{
    printf("Stub Graphics Free Func\n");
}
GRAPHICS_LIB_RENDER_FRAME(GraphicsRenderFrameStub)
{

}

void LoadGraphicsLib(const char* LibName)
{
    HMODULE GraphicsLib = LoadLibrary(LibName);

    PFN_GraphicsLibLoaded* LocalGraphicsLibHasLoaded;
    PFN_InitializeGraphicsLib* LocalInitializeGraphicsLib;
    PFN_FreeGraphicsLib* LocalFreeGraphicsLib;
    FN_GraphicsRenderFrame* LocalGraphicsRenderFrame;

    if (GraphicsLib == 0)
    {
        printf("Failed to load Graphics Lib\n");
        return;    
    }
    
    LocalGraphicsLibHasLoaded = (PFN_GraphicsLibLoaded*)GetProcAddress(GraphicsLib, "GraphicsHasLoaded");
    LocalInitializeGraphicsLib = (PFN_InitializeGraphicsLib*)GetProcAddress(GraphicsLib, "InitializeGraphicsLibrary");
    LocalFreeGraphicsLib = (PFN_FreeGraphicsLib*)GetProcAddress(GraphicsLib, "FreeGraphicsLibrary");
    LocalGraphicsRenderFrame = (FN_GraphicsRenderFrame*)GetProcAddress(GraphicsLib, "GraphicsRenderFrame");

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

    if (LocalGraphicsRenderFrame)
    {
        GraphicsRenderFrame = LocalGraphicsRenderFrame;
    }
}

int CreatePlatformWindow(void);

int main(int count, char** args)
{
    CreatePlatformWindow();

    // Setup stubs and try loading initial library
    {
        GraphicsLibHasLoaded = GraphicsHasLoadedStub;
        InitializeGraphicsLib = InitializeGraphicsLibraryStub;
        FreeGraphicsLib = FreeGraphicsLibraryStub;
        GraphicsRenderFrame = GraphicsRenderFrameStub;

        if (count == 2)
        {
            LoadGraphicsLib(args[1]);
        }
        else
        {
            LoadGraphicsLib("NullGraphics.dll");
        }
    }

    if (InitializeGraphicsLib(&g_window))
    {
        while (g_window.running)
        {
            MSG msg = {0};
            while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE) != 0)
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }

            if (GraphicsLibHasLoaded())
            {
                GraphicsRenderFrame();
            }

            SwapBuffers(g_window.device);
        }
    }

    if (GraphicsLibHasLoaded())
    {
        FreeGraphicsLib();
    }

    return 0;
}

// Copied and Pasted from my nlGameFramework repo
#define NL_LOG(m,...) fprintf(stdout, m,##__VA_ARGS__); fprintf(stdout, "\n");

LRESULT CALLBACK 
window_proc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = {0};

    switch (msg)
    {
		case WM_CLOSE:
		{
            g_window.running = 0;
			DestroyWindow(window);
		}break;

        case WM_DESTROY:
		{
            PostQuitMessage(0);
		}break;

        case WM_KEYDOWN:
        {
            FreeGraphicsLib();

            static int graphics;
            switch (graphics)
            {
                case 0:
                    LoadGraphicsLib("NullGraphics.dll");
                break;

                case 1:
                    LoadGraphicsLib("GLGraphics.dll");
                break;

                default:
                    GraphicsLibHasLoaded = GraphicsHasLoadedStub;
                    InitializeGraphicsLib = InitializeGraphicsLibraryStub;
                    FreeGraphicsLib = FreeGraphicsLibraryStub;
                    GraphicsRenderFrame = GraphicsRenderFrameStub;
                    break;
            }
            InitializeGraphicsLib(&g_window);
            graphics = !graphics;
        }break;

        default:
        {
            result = DefWindowProcW(window,msg, wParam, lParam);
        } break;
    }

    return (result);
}

int CreatePlatformWindow(void)
{
    // These were function parameters before I copied and pasted...
    const char* title = "Spinning Cube";
    int height = 600;
    int width = 600;

    DWORD dw_ex_style = WS_EX_APPWINDOW | WS_EX_WINDOWEDGE;
    DWORD dw_style = WS_OVERLAPPEDWINDOW;

    wchar_t wide_title[50] = {0};
    {
        // todo Assert old_length <= 50
        size_t old_length = strlen(title) + 1;
		if (old_length > 50)
		{
			NL_LOG("The length of the title is greater than 50 characters. the wide title only allocated space for 50 characters");
		}
        size_t converted = 0;
        mbstowcs_s(&converted, wide_title, old_length, title, _TRUNCATE);
    }

    RECT window_rect = {0};
    window_rect.left = (long)0;
    window_rect.right = (long)width;
    window_rect.top = (long)0;
    window_rect.bottom = (long)height;

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpfnWndProc = window_proc;
	wc.hInstance = GetModuleHandle(0);
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpszClassName = wide_title;
	wc.cbClsExtra = 0;                              // No extra window data.
	wc.cbWndExtra = 0;                              // No extra window data.
	wc.hIcon = LoadIcon(0, IDI_APPLICATION);        // Load the default icon.
	wc.hIconSm = LoadIcon(0, IDI_APPLICATION);      // Load the default icon.
	wc.hCursor = LoadCursor(0, IDC_ARROW);          // Load the arrow pointer.
	wc.hbrBackground = 0;                     // No background required for GL.
	wc.lpszMenuName = 0; 

    if (!RegisterClassExW(&wc))
    {
		NL_LOG("Unable to register window class");
        return 0;
    }

    AdjustWindowRectEx(&window_rect, dw_style, 0, dw_ex_style);

    g_window.window = CreateWindowExW(
        dw_ex_style,
		wc.lpszClassName,
		wide_title,
		dw_style,
		CW_USEDEFAULT, CW_USEDEFAULT,
		(window_rect.right - window_rect.left),
		(window_rect.bottom - window_rect.top),
		NULL, NULL, GetModuleHandle(0),
		0
    );

    if (g_window.window == 0)
    {
		NL_LOG("Unable to create window");
        return 0;
    }

    g_window.device = GetDC(g_window.window);
    if (g_window.device == 0)
    {
		NL_LOG("Unable to get DC");
        return 0;
    }

    //@todo: Learn more about zbits and stencil bits
	BYTE colorbits = 32;
	BYTE zbits = 31;
	BYTE stencilbits = 1;
	PIXELFORMATDESCRIPTOR pfd =  // pfd tells Windows how we want things to be.
	{
		sizeof(PIXELFORMATDESCRIPTOR),  // Size of this pixel format descriptor.
		1,                              // Version number.
		PFD_DRAW_TO_WINDOW |            // Format must support window.
		PFD_SUPPORT_OPENGL |            // Format must support opengl.
		PFD_DOUBLEBUFFER,               // Must support double buffering.
		PFD_TYPE_RGBA,                  // Request an rgba format.
		(BYTE)colorbits,                // Select our color depth.
		0, 0, 0, 0, 0, 0,               // Color bits ignored.
		0,                              // No alpha buffer.
		0,                              // Shift bit ignored.
		0,                              // No accumulation buffer.
		0, 0, 0, 0,                     // Accumulation bits ignored.
		(BYTE)zbits,                    // Bits for z-buffer (depth buffer).
		(BYTE)stencilbits,              // Stencil bits.
		0,                              // No auxiliary buffer.
		PFD_MAIN_PLANE,                 // Main drawing layer.
		0,                              // Reserved.
		0, 0, 0                         // Layer masks ignored.
	};

    unsigned int pixel_format = ChoosePixelFormat((HDC)g_window.device, &pfd);

	if (!pixel_format)
	{
		NL_LOG("Unable to choose pixel format");
		return 0;
	}

	if (!SetPixelFormat(g_window.device, pixel_format, &pfd))
	{
		NL_LOG("Unable to set pixel format");
        return 0;
	}
    
	// calculate DPI for scaling
	{
		SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

		const UINT dpi = GetDpiForWindow(g_window.window);
		AdjustWindowRectExForDpi(&window_rect, dw_style, 0, dw_ex_style, dpi);
		SetWindowPos(
			g_window.window,
			0,
			window_rect.left,
			window_rect.top,
			window_rect.right - window_rect.left,
			window_rect.bottom - window_rect.top,
			SWP_NOMOVE);
	}

	ShowWindow(g_window.window, SW_SHOW);
	SetForegroundWindow(g_window.window);
	SetFocus(g_window.window);

    g_window.running = 1;

    return 1;
}
