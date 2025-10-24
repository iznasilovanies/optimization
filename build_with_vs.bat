@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Build with Visual Studio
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
echo Setting up Visual Studio environment...
echo.

REM Пытаемся найти Visual Studio
set "VS_PATH="
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    echo Found Visual Studio 2022 Community
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
    echo Found Visual Studio 2022 Professional
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
    echo Found Visual Studio 2022 Enterprise
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
    echo Found Visual Studio 2019 Community
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat"
    echo Found Visual Studio 2019 Professional
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
    echo Found Visual Studio 2019 Enterprise
) else (
    echo [ERROR] Visual Studio not found!
    echo Please install Visual Studio with C++ development tools.
    echo.
    echo Download from: https://visualstudio.microsoft.com/downloads/
    echo Make sure to install "Desktop development with C++" workload.
    echo.
    pause
    exit /b 1
)

echo.
echo Setting up environment with: %VS_PATH%
call "%VS_PATH%"

echo.
echo Building AUTOTWEAK Ultimate Real...
echo.

REM Создаем директорию bin\x64\Release если не существует
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

REM Компилируем программу
echo Compiling AutoOptimization_CorrectSizes.cpp...
cl.exe /EHsc /std:c++17 ".\AutoOptimization_CorrectSizes.cpp" /Fe:"bin\x64\Release\AutoOptimization_CorrectSizes.exe" /link /SUBSYSTEM:CONSOLE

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
