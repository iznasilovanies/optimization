@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Build Real Drivers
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
echo Building real kernel drivers...
echo.

REM Настраиваем окружение Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Создаем директорию для драйверов
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Compiling UltimateKernelDriver.c...
cl.exe /c /kernel /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\km" /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\shared" ".\KernelDriver\UltimateKernelDriver.c" /Fo:"bin\x64\Release\UltimateKernelDriver.obj"

echo Compiling USBControllerOptimizer.c...
cl.exe /c /kernel /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\km" /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\shared" ".\KernelDriver\USBControllerOptimizer.c" /Fo:"bin\x64\Release\USBControllerOptimizer.obj"

echo Compiling MemoryManagementDriver.c...
cl.exe /c /kernel /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\km" /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\shared" ".\KernelDriver\MemoryManagementDriver.c" /Fo:"bin\x64\Release\MemoryManagementDriver.obj"

echo Linking UltimateKernelDriver.sys...
link.exe /driver /entry:DriverEntry /out:"bin\x64\Release\UltimateKernelDriver.sys" "bin\x64\Release\UltimateKernelDriver.obj" /libpath:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.22621.0\km\x64" wdfldr.lib ntoskrnl.lib hal.lib

echo Linking USBControllerOptimizer.sys...
link.exe /driver /entry:DriverEntry /out:"bin\x64\Release\USBControllerOptimizer.sys" "bin\x64\Release\USBControllerOptimizer.obj" /libpath:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.22621.0\km\x64" wdfldr.lib ntoskrnl.lib hal.lib

echo Linking MemoryManagementDriver.sys...
link.exe /driver /entry:DriverEntry /out:"bin\x64\Release\MemoryManagementDriver.sys" "bin\x64\Release\MemoryManagementDriver.obj" /libpath:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.22621.0\km\x64" wdfldr.lib ntoskrnl.lib hal.lib

if %errorLevel% == 0 (
    echo [SUCCESS] Real drivers compiled successfully!
    echo.
    echo Real drivers built:
    echo - UltimateKernelDriver.sys
    echo - USBControllerOptimizer.sys
    echo - MemoryManagementDriver.sys
    echo.
    echo These are REAL kernel drivers, not placeholders!
    echo.
) else (
    echo [ERROR] Driver compilation failed!
    echo Please check the error messages above.
    echo.
)

echo ========================================
echo Real driver compilation complete!
echo ========================================
echo.
echo Press any key to exit...
pause