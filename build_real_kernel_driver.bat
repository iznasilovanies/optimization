@echo off
setlocal

:: Настройка среды Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Real Kernel Driver Build
echo Сборка реального кернел драйвера
echo ========================================

:: Сборка реального кернел драйвера
echo Сборка RealKernelOptimizer.sys...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" ^
    "KernelDriver\RealKernelOptimizer.c"

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать RealKernelOptimizer.c!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:DriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\RealKernelOptimizer.sys" ^
    RealKernelOptimizer.obj ntoskrnl.lib hal.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать RealKernelOptimizer.sys!
    pause
    exit /b 1
)

echo RealKernelOptimizer.sys успешно собран: bin\x64\Release\RealKernelOptimizer.sys

:: Сборка пользовательской DLL
echo Сборка RealSystemOptimizer.dll...
cl.exe /LD /EHsc /O2 /MT ^
    /I"AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AdvancedOptimizations\RealSystemOptimizer.cpp" ^
    /Fe:"bin\x64\Release\RealSystemOptimizer.dll" ^
    /link kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось собрать RealSystemOptimizer.dll!
    pause
    exit /b 1
)

echo RealSystemOptimizer.dll успешно собран: bin\x64\Release\RealSystemOptimizer.dll

echo ========================================
echo Сборка реального кернел драйвера ЗАВЕРШЕНА!
echo ========================================
pause