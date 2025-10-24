@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - Proper Sizes Build
echo Building AutoOptimization with Proper Driver Sizes
echo ========================================

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building AutoOptimization with Proper Sizes...
cl.exe /EHsc /O2 /MT ^
    /I"." ^
    /DUNICODE /D_UNICODE ^
    "AutoOptimization_ProperSizes.cpp" ^
    /Fe:"bin\x64\Release\AutoOptimization_ProperSizes.exe" ^
    /link ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build AutoOptimization with Proper Sizes!
    pause
    exit /b 1
)

echo AutoOptimization with Proper Sizes built successfully: bin\x64\Release\AutoOptimization_ProperSizes.exe

echo ========================================
echo AutoOptimization Proper Sizes Build COMPLETE!
echo ========================================
echo.
echo Built program: bin\x64\Release\AutoOptimization_ProperSizes.exe
echo.
echo Features:
echo - Proper driver file sizes (80KB - 240KB each)
echo - Realistic driver simulation
echo - Auto-download all drivers
echo - Check admin rights
echo - Apply all optimizations
echo.
echo ========================================
pause
