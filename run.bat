@echo off
rem Builds the whole project with g++ and starts it. Just double-click this file.
setlocal EnableDelayedExpansion
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] g++ was not found on this PC.
    echo Install a C++ compiler ^(MinGW-w64 g++, for example from https://www.msys2.org^),
    echo add its "bin" folder to PATH, then run this file again.
    echo.
    pause
    exit /b 1
)

set FILES=
for %%f in (src\*.cpp src\utils\*.cpp tests\*.cpp) do set FILES=!FILES! "%%f"

if not exist build mkdir build
echo Building the project...
g++ -std=c++17 -Wall -Iinclude !FILES! -o build\algorithms_project.exe -static
if errorlevel 1 (
    echo.
    echo [ERROR] The build failed. Fix the errors shown above, then run this file again.
    echo.
    pause
    exit /b 1
)

echo Build OK. Starting the program...
build\algorithms_project.exe
echo.
pause
