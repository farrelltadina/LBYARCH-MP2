@echo off

nasm -f win64 asmfile.asm -o asmfile.obj

gcc -m64 cfile.c asmfile.obj -o program.exe

if errorlevel 1 (
    echo Compilation failed!
    pause
    exit /b
)

program.exe

pause