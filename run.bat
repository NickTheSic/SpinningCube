
IF "%1"=="" (
    call "_build/main.exe"
    goto end
)

call "_build/main.exe" %1

:end