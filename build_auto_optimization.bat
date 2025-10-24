@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - AutoOptimization Build
echo Building Unified AutoOptimization Program
echo ========================================

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building AutoOptimization Program...
cl.exe /EHsc /O2 /MT ^
    /I"." ^
    /DUNICODE /D_UNICODE ^
    ".\AutoOptimization.cpp" ^
    /Fe:"bin\x64\Release\AutoOptimization.exe" ^
    /link ^
    kernel32.lib advapi32.lib user32.lib psapi.lib

if errorlevel 1 (
    echo ERROR: Failed to build AutoOptimization Program!
    pause
    exit /b 1
)

echo AutoOptimization Program built successfully: bin\x64\Release\AutoOptimization.exe

echo ========================================
echo AutoOptimization Build COMPLETE!
echo ========================================
echo.
echo Built program: bin\x64\Release\AutoOptimization.exe
echo.
echo Features:
echo - Auto-download all drivers
echo - Install all drivers
echo - Apply all optimizations
echo - Unified interface for all optimizations
echo.
echo ========================================
pause
