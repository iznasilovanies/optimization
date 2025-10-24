@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - Download Build
echo Building AutoOptimization with Download
echo ========================================

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building AutoOptimization with Download...
cl.exe /EHsc /O2 /MT ^
    /I"." ^
    /DUNICODE /D_UNICODE ^
    "AutoOptimization_Download.cpp" ^
    /Fe:"bin\x64\Release\AutoOptimization_Download.exe" ^
    /link ^
    kernel32.lib advapi32.lib user32.lib urlmon.lib wininet.lib

if errorlevel 1 (
    echo ERROR: Failed to build AutoOptimization with Download!
    pause
    exit /b 1
)

echo AutoOptimization with Download built successfully: bin\x64\Release\AutoOptimization_Download.exe

echo ========================================
echo AutoOptimization Download Build COMPLETE!
echo ========================================
echo.
echo Built program: bin\x64\Release\AutoOptimization_Download.exe
echo.
echo Features:
echo - Auto-download all drivers
echo - Create driver directories
echo - Check admin rights
echo - Check all drivers
echo - Apply all optimizations
echo.
echo ========================================
pause
