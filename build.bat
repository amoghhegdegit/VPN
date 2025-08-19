@echo off
REM VPN-CPP Build Script for Windows
REM This script builds the VPN project using CMake and Visual Studio

echo ========================================
echo VPN-CPP Build Script
echo ========================================
echo.

REM Check if CMake is available
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from https://cmake.org/download/
    pause
    exit /b 1
)

REM Create build directory
if not exist "build" (
    echo Creating build directory...
    mkdir build
)

cd build

REM Configure the project
echo Configuring project with CMake...
cmake .. -G "Visual Studio 16 2019" -A x64
if %errorlevel% neq 0 (
    echo ERROR: CMake configuration failed
    pause
    exit /b 1
)

REM Build the project
echo.
echo Building project...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo Executables are located in: build\bin
echo - vpn_server.exe
echo - vpn_client.exe
echo.
echo Configuration files:
echo - server.conf
echo - client.conf
echo.
echo To run the server: cd build\bin && vpn_server.exe
echo To run the client: cd build\bin && vpn_client.exe
echo.
pause