#include "GraphicsLib.h"
#include "nlDebug.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <GL/gl.h>

// TODO: Copied the struct instead of making a header
struct win32_window
{
    HWND  window;
    HDC   device;

    int running;
    char pad[4]; //explicit padding (pointers are 8 bits, int is 4)
};

static int GLOBAL_GL_SUCCESS = {0};
static HGLRC GLContext = {0};

#define GL_ARRAY_BUFFER          0x8892		
#define GL_STREAM_DRAW           0x88E0
#define GL_STATIC_DRAW           0x88E4		  
#define GL_DYNAMIC_DRAW          0x88E8		  
#define GL_FRAGMENT_SHADER       0x8B30	  
#define GL_VERTEX_SHADER         0x8B31		  
#define GL_COMPILE_STATUS        0x8B81		  
#define GL_LINK_STATUS           0x8B82		  
#define GL_INFO_LOG_LENGTH       0x8B84	  
#define GL_TEXTURE0              0x84C0			  
#define GL_ELEMENT_ARRAY_BUFFER  0x8893 		  
#define GL_CLAMP_TO_EDGE         0x812F
#define GL_CLAMP_TO_BORDER       0x812D
#define GL_FRAMEBUFFER           0x8D40
#define GL_RENDERBUFFER          0x8D41
#define GL_DEPTH24_STENCIL8      0x88F0
#define GL_COLOR_ATTACHMENT0     0x8CE0
// that all the way to
#define GL_COLOR_ATTACHMENT31    0x8CFF
#define GL_DEPTH_STENCIL_ATTACHMENT 0x821A
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5

typedef void   (APIENTRY* PFNGLATTACHSHADERPROC) (GLuint program, GLuint shader);
PFNGLATTACHSHADERPROC glAttachShader;

typedef void   (APIENTRY* PFNGLBINDBUFFERPROC) (GLenum target, GLuint buffer);
PFNGLBINDBUFFERPROC glBindBuffer;

typedef void   (APIENTRY* PFNGLBINDVERTEXARRAYPROC) (GLuint array);
PFNGLBINDVERTEXARRAYPROC glBindVertexArray;

typedef void   (APIENTRY* PFNGLBUFFERDATAPROC) (GLenum target, ptrdiff_t size, const GLvoid* data, GLenum usage);
PFNGLBUFFERDATAPROC glBufferData;

typedef void   (APIENTRY* PFNGLCOMPILESHADERPROC) (GLuint shader);
PFNGLCOMPILESHADERPROC glCompileShader;

typedef GLuint(APIENTRY* PFNGLCREATEPROGRAMPROC) (void);
PFNGLCREATEPROGRAMPROC glCreateProgram;

typedef GLuint(APIENTRY* PFNGLCREATESHADERPROC) (GLenum type);
PFNGLCREATESHADERPROC glCreateShader;

typedef void   (APIENTRY* PFNGLDELETEBUFFERSPROC) (GLsizei n, const GLuint* buffers);
PFNGLDELETEBUFFERSPROC glDeleteBuffers;

typedef void   (APIENTRY* PFNGLDELETEPROGRAMPROC) (GLuint program);
PFNGLDELETEPROGRAMPROC glDeleteProgram;

typedef void   (APIENTRY* PFNGLDELETESHADERPROC) (GLuint shader);
PFNGLDELETESHADERPROC glDeleteShader;

typedef void   (APIENTRY* PFNGLDELETEVERTEXARRAYSPROC) (GLsizei n, const GLuint* arrays);
PFNGLDELETEVERTEXARRAYSPROC glDeleteVertexArrays;

typedef void   (APIENTRY* PFNGLDETACHSHADERPROC) (GLuint program, GLuint shader);
PFNGLDETACHSHADERPROC glDetachShader;

typedef void   (APIENTRY* PFNGLENABLEVERTEXATTRIBARRAYPROC) (GLuint index);
PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray;

typedef void   (APIENTRY* PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);
PFNGLGENBUFFERSPROC glGenBuffers;

typedef void   (APIENTRY* PFNGLGENVERTEXARRAYSPROC) (GLsizei n, GLuint* arrays);
PFNGLGENVERTEXARRAYSPROC glGenVertexArrays;

typedef GLint(APIENTRY* PFNGLGETATTRIBLOCATIONPROC) (GLuint program, const char* name);
PFNGLGETATTRIBLOCATIONPROC glGetAttribLocation;

typedef void   (APIENTRY* PFNGLGETPROGRAMINFOLOGPROC) (GLuint program, GLsizei bufSize, GLsizei* length, char* infoLog);
PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog;

typedef void   (APIENTRY* PFNGLGETPROGRAMIVPROC) (GLuint program, GLenum pname, GLint* params);
PFNGLGETPROGRAMIVPROC glGetProgramiv;

typedef void   (APIENTRY* PFNGLGETSHADERINFOLOGPROC) (GLuint shader, GLsizei bufSize, GLsizei* length, char* infoLog);
PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog;

typedef void   (APIENTRY* PFNGLGETSHADERIVPROC) (GLuint shader, GLenum pname, GLint* params);
PFNGLGETSHADERIVPROC glGetShaderiv;

typedef void   (APIENTRY* PFNGLLINKPROGRAMPROC) (GLuint program);
PFNGLLINKPROGRAMPROC glLinkProgram;

typedef void   (APIENTRY* PFNGLSHADERSOURCEPROC) (GLuint shader, GLsizei count, const char** string, const GLint* length);
PFNGLSHADERSOURCEPROC glShaderSource;

typedef void   (APIENTRY* PFNGLUSEPROGRAMPROC) (GLuint program);
PFNGLUSEPROGRAMPROC glUseProgram;

typedef void   (APIENTRY* PFNGLVERTEXATTRIBPOINTERPROC) (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid* pointer);
PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer;

typedef void   (APIENTRY* PFNGLBINDATTRIBLOCATIONPROC) (GLuint program, GLuint index, const char* name);
PFNGLBINDATTRIBLOCATIONPROC glBindAttribLocation;

typedef GLint(APIENTRY* PFNGLGETUNIFORMLOCATIONPROC) (GLuint program, const char* name);
PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation;

typedef void   (APIENTRY* PFNGLUNIFORMMATRIX4FVPROC) (GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
PFNGLUNIFORMMATRIX4FVPROC glUniformMatrix4fv;

typedef void   (APIENTRY* PFNGLACTIVETEXTUREPROC) (GLenum texture);
PFNGLACTIVETEXTUREPROC glActiveTexture;

typedef void   (APIENTRY* PFNGLUNIFORM1IPROC) (GLint location, GLint v0);
PFNGLUNIFORM1IPROC glUniform1i;

typedef void   (APIENTRY* PFNGLUNIFORM1FPROC) (GLint location, GLfloat v0);
PFNGLUNIFORM1FPROC glUniform1f;

typedef void   (APIENTRY* PFNGLGENERATEMIPMAPPROC) (GLenum target);
PFNGLGENERATEMIPMAPPROC glGenerateMipmap;

typedef void   (APIENTRY* PFNGLDISABLEVERTEXATTRIBARRAYPROC) (GLuint index);
PFNGLDISABLEVERTEXATTRIBARRAYPROC glDisableVertexAttribArray;

typedef void   (APIENTRY* PFNGLUNIFORM2FVPROC) (GLint location, GLsizei count, const GLfloat* value);
PFNGLUNIFORM2FVPROC glUniform2fv;

typedef void   (APIENTRY* PFNGLUNIFORM3FVPROC) (GLint location, GLsizei count, const GLfloat* value);
PFNGLUNIFORM3FVPROC glUniform3fv;

typedef void   (APIENTRY* PFNGLUNIFORM4FVPROC) (GLint location, GLsizei count, const GLfloat* value);
PFNGLUNIFORM4FVPROC glUniform4fv;

typedef void   (APIENTRY* PFNGLBUFFERSUBDATAPROC)  (GLenum target, ptrdiff_t offset, ptrdiff_t size, const void* data);
PFNGLBUFFERSUBDATAPROC glBufferSubData;

typedef void   (APIENTRY* PFNGLGENFRAMEBUFFERPROC) (GLsizei n, const GLuint* buffers);
PFNGLGENFRAMEBUFFERPROC glGenFramebuffers;

typedef void   (APIENTRY* PFNGLBINDFRAMEBUFFERPROC) (GLenum target, GLuint buffer);
PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer;

// TODO:  These are the incorrect types to be using
typedef void   (APIENTRY* PFNGLGETBUFFERSUBDATA) (GLenum target, ptrdiff_t offset, ptrdiff_t size, void* data);
PFNGLGETBUFFERSUBDATA glGetBufferSubData;

typedef void (APIENTRY* PFNGLFRAMEBUFFERTEXTURE2DPROC)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
PFNGLFRAMEBUFFERTEXTURE2DPROC glFramebufferTexture2D;

typedef void (APIENTRY* PFNGLDELETEFRAMEBUFFERSPROC)(GLsizei n, const GLuint *framebuffers);
PFNGLDELETEFRAMEBUFFERSPROC glDeleteFramebuffers;

typedef void (APIENTRY* PFNGLGENRENDERBUFFERSPROC)(GLsizei n, GLuint *renderbuffers);
PFNGLGENRENDERBUFFERSPROC glGenRenderbuffers;

typedef void (APIENTRY* PFNGLDELETERENDERBUFFERSPROC)(GLsizei n, const GLuint *renderbuffers);
PFNGLDELETERENDERBUFFERSPROC glDeleteRenderbuffers;

typedef void (APIENTRY* PFNGLBINDRENDERBUFFERPROC)(GLenum target, GLuint renderbuffer);
PFNGLBINDRENDERBUFFERPROC glBindRenderbuffer;

typedef void (APIENTRY* PFNGLRENDERBUFFERSTORAGEPROC)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height);
PFNGLRENDERBUFFERSTORAGEPROC glRenderbufferStorage;

typedef GLenum (APIENTRY* PFNGLCHECKFRAMEBUFFERSTATUSPROC)(GLenum target);
PFNGLCHECKFRAMEBUFFERSTATUSPROC glCheckFramebufferStatus;

typedef void (APIENTRY* PFNGLBINDRENDERBUFFERPROC)(GLenum target, GLuint renderbuffer);
PFNGLBINDRENDERBUFFERPROC glBindRenderbuffer;

typedef void (APIENTRY* PFNGLFRAMEBUFFERRENDERBUFFERPROC)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
PFNGLFRAMEBUFFERRENDERBUFFERPROC glFramebufferRenderbuffer;

typedef void (APIENTRY* PFNGLBUFFERSUBDATAPROC)(GLenum target, ptrdiff_t offset, ptrdiff_t size, const void * data);
PFNGLBUFFERSUBDATAPROC glBufferSubData;


int init_gl(void);
int create_HGLRC(win32_window* const window)
{
    // Throwing this here...
    // This is supposed to be for the GL specific code
	GLContext = wglCreateContext(window->device);
	if (GLContext == 0)
	{
		NL_LOG("Unable to create wgl context");
		return 0;
	}

	if (!wglMakeCurrent(window->device, GLContext))
	{
		NL_LOG("Unable for wgl to Make Current device, context");
		return 0;
	}

	typedef BOOL(WINAPI* PFNWGLSWAPINTERVALEXTPROC) (int interval);
	PFNWGLSWAPINTERVALEXTPROC wglSwap = (PFNWGLSWAPINTERVALEXTPROC)wglGetProcAddress("wglSwapIntervalEXT");
	if (wglSwap != 0)
	{
		wglSwap(0);
	}

	// Displays the graphics card used
	{
		char* rendererString;
		rendererString = (char*)glGetString(GL_RENDERER);
		if (rendererString) {
			NL_LOG("%s\n", rendererString);
		}
	}

    return 1;
}

GRAPHICS_LIB_HAS_LOADED_FUNC(GraphicsHasLoaded)
{
    return GLOBAL_GL_SUCCESS;
}

GRAPHICS_LIB_INITIALIZE_FUNC(InitializeGraphicsLibrary)
{
    if (create_HGLRC(window) == 0)
    {
        NL_LOG("Open GL Graphics Lib has failed to create GL context");
        return 0;
    }

    if (init_gl() == 0)
    {
        NL_LOG("Open GL Graphics Lib Has failed Initialized");
        return 0;
    }

    GLOBAL_GL_SUCCESS = 1;
    NL_LOG("Open GL Graphics Lib Has Initialized");

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable( GL_BLEND );

    glClearColor(0.0f,0.3f,0.8f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    return 1;
}

GRAPHICS_LIB_RENDER_FRAME(GraphicsRenderFrame)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

GRAPHICS_LIB_FREE_FUNC(FreeGraphicsLibrary)
{
    NL_LOG("Open GL Graphics Lib Has been freed");
    GLOBAL_GL_SUCCESS = 0; // We are no longer loaded in GL
}


int init_gl(void)
{
#define LOAD_GL_EXTENSION(type, fn) fn = (type)wglGetProcAddress(#fn); if (fn == 0){NL_LOG("Failed to get Proc Address for %s Error: %ld\n", #fn, GetLastError()); return 0;} 
    {
        LOAD_GL_EXTENSION(PFNGLATTACHSHADERPROC, glAttachShader);
        LOAD_GL_EXTENSION(PFNGLBINDBUFFERPROC, glBindBuffer);
        LOAD_GL_EXTENSION(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray);
        LOAD_GL_EXTENSION(PFNGLBUFFERDATAPROC, glBufferData);
        LOAD_GL_EXTENSION(PFNGLCOMPILESHADERPROC, glCompileShader);
        LOAD_GL_EXTENSION(PFNGLCREATEPROGRAMPROC, glCreateProgram);
        LOAD_GL_EXTENSION(PFNGLCREATESHADERPROC, glCreateShader);
        LOAD_GL_EXTENSION(PFNGLDELETEBUFFERSPROC, glDeleteBuffers);
        LOAD_GL_EXTENSION(PFNGLDELETEPROGRAMPROC, glDeleteProgram);
        LOAD_GL_EXTENSION(PFNGLDELETESHADERPROC, glDeleteShader);
        LOAD_GL_EXTENSION(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays);
        LOAD_GL_EXTENSION(PFNGLDETACHSHADERPROC, glDetachShader);
        LOAD_GL_EXTENSION(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray);
        LOAD_GL_EXTENSION(PFNGLGENBUFFERSPROC, glGenBuffers);
        LOAD_GL_EXTENSION(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays);
        LOAD_GL_EXTENSION(PFNGLGETATTRIBLOCATIONPROC, glGetAttribLocation);
        LOAD_GL_EXTENSION(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog);
        LOAD_GL_EXTENSION(PFNGLGETPROGRAMIVPROC, glGetProgramiv);
        LOAD_GL_EXTENSION(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog);
        LOAD_GL_EXTENSION(PFNGLGETSHADERIVPROC, glGetShaderiv);
        LOAD_GL_EXTENSION(PFNGLLINKPROGRAMPROC, glLinkProgram);
        LOAD_GL_EXTENSION(PFNGLSHADERSOURCEPROC, glShaderSource);
        LOAD_GL_EXTENSION(PFNGLUSEPROGRAMPROC, glUseProgram);
        LOAD_GL_EXTENSION(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer);
        LOAD_GL_EXTENSION(PFNGLBINDATTRIBLOCATIONPROC, glBindAttribLocation);
        LOAD_GL_EXTENSION(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation);
        LOAD_GL_EXTENSION(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv);
        LOAD_GL_EXTENSION(PFNGLACTIVETEXTUREPROC, glActiveTexture);
        LOAD_GL_EXTENSION(PFNGLUNIFORM1IPROC, glUniform1i);
        LOAD_GL_EXTENSION(PFNGLUNIFORM1FPROC, glUniform1f);
        LOAD_GL_EXTENSION(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap);
        LOAD_GL_EXTENSION(PFNGLDISABLEVERTEXATTRIBARRAYPROC, glDisableVertexAttribArray);
        LOAD_GL_EXTENSION(PFNGLUNIFORM2FVPROC, glUniform2fv);
        LOAD_GL_EXTENSION(PFNGLUNIFORM3FVPROC, glUniform3fv);
        LOAD_GL_EXTENSION(PFNGLUNIFORM4FVPROC, glUniform4fv);
        LOAD_GL_EXTENSION(PFNGLBUFFERSUBDATAPROC, glBufferSubData);
        LOAD_GL_EXTENSION(PFNGLGENFRAMEBUFFERPROC, glGenFramebuffers);
        LOAD_GL_EXTENSION(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer);
        LOAD_GL_EXTENSION(PFNGLGETBUFFERSUBDATA, glGetBufferSubData);
        LOAD_GL_EXTENSION(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D);
        LOAD_GL_EXTENSION(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers);
        LOAD_GL_EXTENSION(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers);
        LOAD_GL_EXTENSION(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers);
        LOAD_GL_EXTENSION(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers);
        LOAD_GL_EXTENSION(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer);
        LOAD_GL_EXTENSION(PFNGLRENDERBUFFERSTORAGEPROC, glRenderbufferStorage);
        LOAD_GL_EXTENSION(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus);
        LOAD_GL_EXTENSION(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer);
        LOAD_GL_EXTENSION(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer);
        LOAD_GL_EXTENSION(PFNGLBUFFERSUBDATAPROC, glBufferSubData);
    }
#undef LOAD_GL_EXTENSION

    return 1;
}