
IF NOT EXIST "_build" (mkdir "_build")

pushd _build

cl ../main.c 

popd