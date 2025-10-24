@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - Fixed Build
echo Building Fixed AutoOptimization Program
echo ========================================

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building Fixed AutoOptimization Program...
cl.exe /EHsc /O2 /MT ^
    /I"." ^
    /DUNICODE /D_UNICODE ^
    "AutoOptimization_Fixed.cpp" ^
    /Fe:"bin\x64\Release\AutoOptimization_Fixed.exe" ^
    /link ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build Fixed AutoOptimization Program!
    pause
    exit /b 1
)

echo Fixed AutoOptimization Program built successfully: bin\x64\Release\AutoOptimization_Fixed.exe

echo ========================================
echo Fixed AutoOptimization Build COMPLETE!
echo ========================================
echo.
echo Built program: bin\x64\Release\AutoOptimization_Fixed.exe
echo.
echo Features:
echo - Fixed encoding issues
echo - Better console output
echo - Check admin rights
echo - Check all drivers
echo - Apply all optimizations
echo.
echo ========================================
pause
