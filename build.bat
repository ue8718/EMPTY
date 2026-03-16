@echo off
REM ======================================================================
REM EMPTY Build Script
REM Usage:  build.bat [debug|release]   (default: release)
REM
REM Prerequisites:
REM   1. Install "Visual Studio Build Tools" (free)
REM      https://visualstudio.microsoft.com/downloads/
REM      - Select "Desktop development with C++" workload
REM      - Make sure "C++ MFC for latest build tools" is checked
REM   2. Install CMake: https://cmake.org/download/
REM   3. AM3XVS project must be in sibling folder: ..\AM3XVS\
REM ======================================================================

set BUILD_TYPE=%1
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release

echo.
echo ========================================
echo  EMPTY Build System
echo  Template Tool
echo  Configuration: %BUILD_TYPE%
echo ========================================
echo.

REM --- Check AM3XVS dependency ---
if not exist "..\AM3XVS\usb_io.cpp" (
    echo [ERROR] Cannot find AM3XVS project at ..\AM3XVS\
    echo         EMPTY requires AM3XVS shared sources.
    echo         Ensure AM3XVS folder is in the same parent directory.
    exit /b 1
)
echo [INFO] Found AM3XVS project at ..\AM3XVS\

REM --- Check if MSVC environment is already set up ---
where cl.exe >nul 2>&1
if not errorlevel 1 (
    echo [INFO] MSVC environment already active.
    goto :vc_ready
)

REM --- Find vcvarsall.bat (search newest version first) ---
set VCVARS=
for %%p in (
    "C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat"
) do (
    if exist %%p (
        set VCVARS=%%p
        goto :found_vc
    )
)

REM --- Try vswhere as fallback ---
set VSWHERE="%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist %VSWHERE% (
    for /f "usebackq tokens=*" %%i in (`%VSWHERE% -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        if exist "%%i\VC\Auxiliary\Build\vcvarsall.bat" (
            set VCVARS="%%i\VC\Auxiliary\Build\vcvarsall.bat"
            goto :found_vc
        )
    )
)

echo [ERROR] Cannot find Visual Studio Build Tools.
echo         Please install from: https://visualstudio.microsoft.com/downloads/
exit /b 1

:found_vc
echo [INFO] Using: %VCVARS%
echo [INFO] Setting up MSVC environment (x86)...
call %VCVARS% x86 >nul 2>&1

:vc_ready
REM --- Check cmake ---
where cmake >nul 2>&1
if errorlevel 1 (
    echo [ERROR] CMake not found. Please install from: https://cmake.org/download/
    exit /b 1
)

REM --- Create build directory ---
if not exist build mkdir build
cd build

REM --- Choose generator ---
set CMAKE_GEN="NMake Makefiles"
where ninja >nul 2>&1
if not errorlevel 1 (
    set CMAKE_GEN="Ninja"
    echo [INFO] Using Ninja generator.
) else (
    echo [INFO] Using NMake generator.
)

REM --- Configure ---
echo.
echo [INFO] Configuring with CMake...
cmake -G %CMAKE_GEN% -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ..
if errorlevel 1 (
    echo [ERROR] CMake configuration failed.
    cd ..
    exit /b 1
)

REM --- Build ---
echo.
echo [INFO] Building EMPTY.exe (%BUILD_TYPE%)...
cmake --build . --config %BUILD_TYPE%
if errorlevel 1 (
    echo [ERROR] Build failed.
    cd ..
    exit /b 1
)

cd ..

echo.
echo ========================================
echo  BUILD SUCCESSFUL!
echo  Output: bin\%BUILD_TYPE%\EMPTY.exe
echo ========================================
echo.
