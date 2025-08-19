@echo off
REM Build script for Simple VPN GUI Application
REM Uses native Windows API - no external dependencies required

echo ========================================
echo Simple VPN GUI Application Build Script
echo ========================================

REM Check if we're in the correct directory
if not exist "vpn_gui_simple.h" (
    echo ERROR: vpn_gui_simple.h not found. Please run this script from the VPN project directory.
    pause
    exit /b 1
)

REM Try different compiler options
echo Attempting to build with available compilers...
echo.

REM Option 1: Try Visual Studio cl.exe
echo [1/4] Trying Visual Studio cl.exe...
cl.exe >nul 2>&1
if %errorlevel% equ 0 (
    echo Found Visual Studio compiler, building...
    cl.exe /EHsc /std:c++17 /DWIN32 /D_WINDOWS /I. ^^
        vpn_gui_simple.cpp vpn_gui_simple_utils.cpp ^^
        vpn_config.cpp packet_handler.cpp encryption.cpp logger.cpp vpn_client.cpp ^^
        /Fe:vpn_gui_simple.exe ^^
        /link user32.lib gdi32.lib comctl32.lib ws2_32.lib
    
    if %errorlevel% equ 0 (
        echo.
        echo ========================================
        echo Build completed successfully with cl.exe!
        echo ========================================
        echo Executable: vpn_gui_simple.exe
        goto :success
    ) else (
        echo cl.exe build failed, trying next option...
    )
) else (
    echo cl.exe not found in PATH
)

echo.

REM Option 2: Try MinGW g++
echo [2/4] Trying MinGW g++...
g++.exe --version >nul 2>&1
if %errorlevel% equ 0 (
    echo Found MinGW g++, building...
    g++.exe -std=c++17 -DWIN32 -D_WINDOWS -I. ^^
        vpn_gui_simple.cpp vpn_gui_simple_utils.cpp ^^
        vpn_config.cpp packet_handler.cpp encryption.cpp logger.cpp vpn_client.cpp ^^
        -o vpn_gui_simple.exe ^^
        -luser32 -lgdi32 -lcomctl32 -lws2_32 -static-libgcc -static-libstdc++
    
    if %errorlevel% equ 0 (
        echo.
        echo ========================================
        echo Build completed successfully with g++!
        echo ========================================
        echo Executable: vpn_gui_simple.exe
        goto :success
    ) else (
        echo g++ build failed, trying next option...
    )
) else (
    echo g++ not found in PATH
)

echo.

REM Option 3: Try TDM-GCC
echo [3/4] Trying TDM-GCC...
if exist "C:\TDM-GCC-64\bin\g++.exe" (
    echo Found TDM-GCC, building...
    "C:\TDM-GCC-64\bin\g++.exe" -std=c++17 -DWIN32 -D_WINDOWS -I. ^^
        vpn_gui_simple.cpp vpn_gui_simple_utils.cpp ^^
        vpn_config.cpp packet_handler.cpp encryption.cpp logger.cpp vpn_client.cpp ^^
        -o vpn_gui_simple.exe ^^
        -luser32 -lgdi32 -lcomctl32 -lws2_32 -static-libgcc -static-libstdc++
    
    if %errorlevel% equ 0 (
        echo.
        echo ========================================
        echo Build completed successfully with TDM-GCC!
        echo ========================================
        echo Executable: vpn_gui_simple.exe
        goto :success
    ) else (
        echo TDM-GCC build failed, trying next option...
    )
) else (
    echo TDM-GCC not found at C:\TDM-GCC-64\bin\g++.exe
)

echo.

REM Option 4: Try to find Visual Studio through vswhere
echo [4/4] Searching for Visual Studio installation...
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
    for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        set "VS_PATH=%%i"
    )
    
    if defined VS_PATH (
        echo Found Visual Studio at: %VS_PATH%
        call "%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
        
        cl.exe /EHsc /std:c++17 /DWIN32 /D_WINDOWS /I. ^^
            vpn_gui_simple.cpp vpn_gui_simple_utils.cpp ^^
            vpn_config.cpp packet_handler.cpp encryption.cpp logger.cpp vpn_client.cpp ^^
            /Fe:vpn_gui_simple.exe ^^
            /link user32.lib gdi32.lib comctl32.lib ws2_32.lib
        
        if %errorlevel% equ 0 (
            echo.
            echo ========================================
            echo Build completed successfully with Visual Studio!
            echo ========================================
            echo Executable: vpn_gui_simple.exe
            goto :success
        ) else (
            echo Visual Studio build failed
        )
    )
)

REM If we get here, all build attempts failed
echo.
echo ========================================
echo ERROR: All build attempts failed!
echo ========================================
echo.
echo No suitable C++ compiler found. Please install one of the following:
echo.
echo 1. Visual Studio Community (Recommended)
echo    Download: https://visualstudio.microsoft.com/vs/community/
echo    - Install "Desktop development with C++" workload
echo.
echo 2. MinGW-w64
echo    Download: https://www.mingw-w64.org/downloads/
echo    - Add to PATH: C:\mingw64\bin
echo.
echo 3. TDM-GCC
echo    Download: https://jmeubank.github.io/tdm-gcc/
echo    - Install to default location: C:\TDM-GCC-64
echo.
echo After installing a compiler, run this script again.
echo.
pause
exit /b 1

:success
echo.
echo To run the Simple VPN GUI:
echo   vpn_gui_simple.exe
echo.
echo Features:
echo - Native Windows GUI (no external dependencies)
echo - VPN connection management
echo - Real-time statistics
echo - Configuration management
echo - Logging and monitoring
echo.
echo Note: The GUI will create a configuration file 'vpn_simple_config.ini'
echo       in the same directory when you save settings.
echo.
pause