@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Final Build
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
echo Building AUTOTWEAK Ultimate Real with Driver Installation...
echo.

REM Создаем директорию bin\x64\Release если не существует
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

REM Компилируем программу
echo Compiling AutoOptimization_CorrectSizes.cpp...
cl.exe /EHsc /std:c++17 /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\ucrt" /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\um" /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\shared" ".\AutoOptimization_CorrectSizes.cpp" /Fe:"bin\x64\Release\AutoOptimization_CorrectSizes.exe" /link /SUBSYSTEM:CONSOLE

if %errorLevel% == 0 (
    echo [SUCCESS] Compilation completed successfully!
    echo.
    echo Program built: bin\x64\Release\AutoOptimization_CorrectSizes.exe
    echo.
    echo Features included:
    echo - Auto-download all 17 drivers
    echo - Install drivers as Windows services
    echo - Start drivers automatically
    echo - Check driver status via sc query
    echo - Apply all optimizations
    echo - Real registry manipulation
    echo - System analysis
    echo.
    echo ========================================
    echo READY TO RUN!
    echo ========================================
    echo.
    echo To run the program:
    echo bin\x64\Release\AutoOptimization_CorrectSizes.exe
    echo.
) else (
    echo [ERROR] Compilation failed!
    echo Please check the error messages above.
    echo.
)

echo ========================================
echo Build complete!
echo ========================================
echo.
echo Press any key to exit...
pause