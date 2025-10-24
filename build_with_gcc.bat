@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Build with GCC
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
echo Building AUTOTWEAK Ultimate Real with GCC...
echo.

REM Создаем директорию bin\x64\Release если не существует
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

REM Проверяем наличие g++
g++ --version >nul 2>&1
if %errorLevel% == 0 (
    echo [OK] GCC compiler found
    echo.
    echo Compiling AutoOptimization_CorrectSizes.cpp...
    g++ -std=c++17 -O2 -Wall -Wextra ".\AutoOptimization_CorrectSizes.cpp" -o "bin\x64\Release\AutoOptimization_CorrectSizes.exe" -static-libgcc -static-libstdc++
    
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
) else (
    echo [ERROR] GCC compiler not found!
    echo.
    echo Please install one of the following:
    echo 1. MinGW-w64: https://www.mingw-w64.org/downloads/
    echo 2. TDM-GCC: https://jmeubank.github.io/tdm-gcc/
    echo 3. MSYS2: https://www.msys2.org/
    echo.
    echo Or use Visual Studio build script instead.
    echo.
)

echo ========================================
echo Build complete!
echo ========================================
echo.
echo Press any key to exit...
pause
