@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Run as Administrator
echo ========================================
echo.

REM Проверяем права администратора
net session >nul 2>&1
if %errorLevel% == 0 (
    echo [OK] Running as Administrator
    echo.
    echo Starting AUTOTWEAK Ultimate Real...
    echo.
    
    REM Запускаем программу
    "bin\x64\Release\AutoOptimization_Fixed.exe"
    
) else (
    echo [ERROR] This script must be run as Administrator!
    echo.
    echo Right-click and select "Run as administrator"
    echo.
    echo Press any key to exit...
    pause
    exit /b 1
)

echo.
echo Press any key to exit...
pause
