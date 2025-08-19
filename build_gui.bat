@echo off
REM Build script for VPN GUI Application
REM This script sets up Dear ImGui dependencies and builds the GUI application

echo ========================================
echo VPN GUI Application Build Script
echo ========================================

REM Check if CMake is available
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: CMake not found. Please install CMake and add it to PATH.
    echo Download from: https://cmake.org/download/
    pause
    exit /b 1
)

REM Check if Git is available (for downloading dependencies)
git --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: Git not found. Please install Git and add it to PATH.
    echo Download from: https://git-scm.com/download/win
    pause
    exit /b 1
)

REM Create dependencies directory
if not exist "deps" mkdir deps
cd deps

echo Downloading Dear ImGui...
if not exist "imgui" (
    git clone --depth 1 https://github.com/ocornut/imgui.git
    if %errorlevel% neq 0 (
        echo ERROR: Failed to download Dear ImGui
        cd ..
        pause
        exit /b 1
    )
) else (
    echo Dear ImGui already exists, updating...
    cd imgui
    git pull
    cd ..
)

echo Downloading GLFW...
if not exist "glfw" (
    git clone --depth 1 https://github.com/glfw/glfw.git
    if %errorlevel% neq 0 (
        echo ERROR: Failed to download GLFW
        cd ..
        pause
        exit /b 1
    )
) else (
    echo GLFW already exists, updating...
    cd glfw
    git pull
    cd ..
)

echo Downloading GL3W...
if not exist "gl3w" (
    git clone --depth 1 https://github.com/skaslev/gl3w.git
    if %errorlevel% neq 0 (
        echo ERROR: Failed to download GL3W
        cd ..
        pause
        exit /b 1
    )
    
    REM Generate GL3W files
    cd gl3w
    python gl3w_gen.py
    if %errorlevel% neq 0 (
        echo WARNING: Failed to generate GL3W files. You may need Python.
        echo You can download pre-generated files or install Python.
    )
    cd ..
) else (
    echo GL3W already exists, updating...
    cd gl3w
    git pull
    cd ..
)

cd ..

REM Copy dependencies to project directory
echo Copying dependencies to project directory...

if exist "deps\imgui" (
    if not exist "imgui" mkdir imgui
    xcopy /E /Y "deps\imgui\*.h" imgui\ >nul
    xcopy /E /Y "deps\imgui\*.cpp" imgui\ >nul
    if not exist "imgui\backends" mkdir imgui\backends
    xcopy /E /Y "deps\imgui\backends\*glfw*" imgui\backends\ >nul
    xcopy /E /Y "deps\imgui\backends\*opengl3*" imgui\backends\ >nul
)

if exist "deps\gl3w" (
    if not exist "gl3w" mkdir gl3w
    xcopy /E /Y "deps\gl3w\include" gl3w\ >nul
    xcopy /E /Y "deps\gl3w\src" gl3w\ >nul
)

REM Create build directory
if not exist "build_gui" mkdir build_gui
cd build_gui

echo Configuring CMake for GUI build...
cmake -G "Visual Studio 16 2019" -A x64 -S .. -B . -f ../CMakeLists_GUI.txt
if %errorlevel% neq 0 (
    echo Trying with different generator...
    cmake -G "MinGW Makefiles" -S .. -B . -f ../CMakeLists_GUI.txt
    if %errorlevel% neq 0 (
        echo ERROR: CMake configuration failed
        cd ..
        pause
        exit /b 1
    )
)

echo Building VPN GUI application...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo ERROR: Build failed
    cd ..
    pause
    exit /b 1
)

cd ..

echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo Executable location: build_gui\bin\Release\vpn_gui.exe
echo                   or: build_gui\bin\vpn_gui.exe
echo.
echo To run the GUI application:
echo   cd build_gui\bin\Release
echo   vpn_gui.exe
echo.
echo Note: Make sure you have the Visual C++ Redistributable installed
echo Download from: https://aka.ms/vs/17/release/vc_redist.x64.exe
echo.
pause