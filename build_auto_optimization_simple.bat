@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - AutoOptimization Simple Build
echo Building Simplified AutoOptimization Program
echo ========================================

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building AutoOptimization Simple Program...
cl.exe /EHsc /O2 /MT ^
    /I"." ^
    /DUNICODE /D_UNICODE ^
    ".\AutoOptimization_Simple.cpp" ^
    /Fe:"bin\x64\Release\AutoOptimization.exe" ^
    /link ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build AutoOptimization Simple Program!
    pause
    exit /b 1
)

echo AutoOptimization Simple Program built successfully: bin\x64\Release\AutoOptimization.exe

echo ========================================
echo AutoOptimization Simple Build COMPLETE!
echo ========================================
echo.
echo Built program: bin\x64\Release\AutoOptimization.exe
echo.
echo Features:
echo - Auto-download all drivers
echo - Install all drivers
echo - Apply all optimizations
echo - Unified interface for all optimizations
echo - Simplified version without complex dependencies
echo.
echo ========================================
pause
