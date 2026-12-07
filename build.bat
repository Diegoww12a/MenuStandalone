@echo off
setlocal
set PATH=C:\msys64\ucrt64\bin;%PATH%
cd /d "%~dp0"

g++.exe -std=c++17 -O2 -DUNICODE -D_UNICODE -mwindows -static ^
  -static-libgcc -static-libstdc++ ^
  main.cpp -o MenuStandalone.exe ^
  -luser32 -lgdi32 -lwinmm -lshell32

if errorlevel 1 (
  echo.
  echo BUILD FALHOU.
) else (
  echo.
  echo BUILD OK - MenuStandalone.exe
)
pause
