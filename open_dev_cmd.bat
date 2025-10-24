@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Open Developer Command Prompt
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
echo Opening Developer Command Prompt...
echo.

REM Пытаемся найти и запустить Developer Command Prompt
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" (
    echo Found Visual Studio 2022 Community
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\Common7\Tools\VsDevCmd.bat" (
    echo Found Visual Studio 2022 Professional
    call "C:\Program Files\Microsoft Visual Studio\2022\Professional\Common7\Tools\VsDevCmd.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\Common7\Tools\VsDevCmd.bat" (
    echo Found Visual Studio 2022 Enterprise
    call "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\Common7\Tools\VsDevCmd.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\Common7\Tools\VsDevCmd.bat" (
    echo Found Visual Studio 2019 Community
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\Common7\Tools\VsDevCmd.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\Common7\Tools\VsDevCmd.bat" (
    echo Found Visual Studio 2019 Professional
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\Common7\Tools\VsDevCmd.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\Common7\Tools\VsDevCmd.bat" (
    echo Found Visual Studio 2019 Enterprise
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\Common7\Tools\VsDevCmd.bat"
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
echo Developer Command Prompt is now active!
echo.
echo You can now run the following commands:
echo 1. cl.exe /EHsc /std:c++17 ".\AutoOptimization_CorrectSizes.cpp" /Fe:"bin\x64\Release\AutoOptimization_CorrectSizes.exe" /link /SUBSYSTEM:CONSOLE
echo 2. bin\x64\Release\AutoOptimization_CorrectSizes.exe
echo.
echo Press any key to exit...
pause
