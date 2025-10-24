@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - VM Package
echo ========================================
echo.

REM Проверяем права администратора
net session >nul 2>&1
if %errorLevel% == 0 (
    echo [OK] Running as Administrator
) else (
    echo [ERROR] This script must be run as Administrator!
    echo Right-click and select "Run as administrator"
    pause
    exit /b 1
)

echo.
echo VM Package Contents:
echo - AutoOptimization_Fixed.exe (Fixed version with Unicode support)
echo - compile_fixed_with_libs.bat (Compilation script)
echo - AutoOptimization_Fixed.cpp (Source code)
echo - All 17 driver files with correct sizes
echo - Driver installation and management scripts
echo - VM_INSTRUCTIONS.md (Detailed instructions)
echo.

echo ========================================
echo READY TO USE ON VM!
echo ========================================
echo.
echo To run the program:
echo AutoOptimization_Fixed.exe
echo.
echo To recompile if needed:
echo compile_fixed_with_libs.bat
echo.

echo ========================================
echo VM Package Complete!
echo ========================================
echo.
echo Press any key to exit...
pause
