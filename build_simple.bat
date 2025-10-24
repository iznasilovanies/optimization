@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - Simple Build
echo Building Simple AutoOptimization Program
echo ========================================

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building Simple AutoOptimization Program...
cl.exe /EHsc /O2 /MT ^
    /I"." ^
    /DUNICODE /D_UNICODE ^
    "SimpleAutoOptimization.cpp" ^
    /Fe:"bin\x64\Release\AutoOptimization.exe" ^
    /link ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build Simple AutoOptimization Program!
    pause
    exit /b 1
)

echo Simple AutoOptimization Program built successfully: bin\x64\Release\AutoOptimization.exe

echo ========================================
echo Simple AutoOptimization Build COMPLETE!
echo ========================================
echo.
echo Built program: bin\x64\Release\AutoOptimization.exe
echo.
echo Features:
echo - Check admin rights
echo - Check all drivers
echo - Apply all optimizations
echo - Simple version without complex dependencies
echo.
echo ========================================
pause
