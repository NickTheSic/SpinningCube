
@echo off
IF NOT EXIST "_build" (mkdir "_build")

pushd _build
set CommonCompilerFlags=/Wall /wd4191 /Zi /I../header
set GraphicsLibExports=/EXPORT:GraphicsHasLoaded /EXPORT:InitializeGraphicsLibrary /EXPORT:FreeGraphicsLibrary /EXPORT:GraphicsRenderFrame

@echo on
cl %CommonCompilerFlags% /LD ../src/GLGraphics.c User32.lib gdi32.lib OpenGl32.lib /DLL -FmGLGraphicsLib.map /link %GraphicsLibExports%

cl %CommonCompilerFlags% /LD ../src/NullGraphics.c /DLL -FmNullGraphicsLib.map /link %GraphicsLibExports%

cl %CommonCompilerFlags% ../src/main.c User32.lib gdi32.lib -Fmmain.map
@echo off

popd
@echo on