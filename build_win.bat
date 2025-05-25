
IF NOT EXIST "_build" (mkdir "_build")

pushd _build
set CommonCompilerFlags=/Wall /wd4191 /Zi
set GraphicsLibExports=/EXPORT:GraphicsHasLoaded /EXPORT:InitializeGraphicsLibrary /EXPORT:FreeGraphicsLibrary

cl %CommonCompilerFlags% /LD ../NullGraphics.c /DLL -FmNullGraphicsLib.map /link %GraphicsLibExports%

cl %CommonCompilerFlags% ../main.c -Fmmain.map

popd