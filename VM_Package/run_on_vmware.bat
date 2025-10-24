@subject off
echo ========================================
echo AUTOTWEAK Ultimate Real - Run on VMWare
echo ========================================
echo.

echo VMWare Environment Detected
echo.

echo IMPORTANT: Run this as Administrator!
echo Right-click and select "Run as administrator"
echo.

REM Проверяем права администратора
net session >nul 2>&1
if %errorLevel% == 0 (
    echo [OK] Running as Administrator
    echo.
    echo Starting AUTOTWEAK Ultimate Real on VMWare...
    echo.
    
    REM Запускаем программу
    "AutoOptimization_Fixed.exe"
    
) else (
    echo [ERROR] This script must be run as Administrator!
    echo.
    echo VMWare Instructions:
    echo 1. Right-click on this file
    echo 2. Select "Run as administrator"
    echo 3. Click "Yes" when prompted
    echo.
    echo Press any key to exit...
    pause
    exit /b 1
)

echo.
echo Program completed!
echo.
echo Press any key to exit...
pause
