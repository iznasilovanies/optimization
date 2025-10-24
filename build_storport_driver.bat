@echo off
setlocal

:: Настройка среды Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK StorPort Optimizer Build
echo Сборка StorPortOptimizer кернел драйвера
echo ========================================

:: Сборка StorPortOptimizer кернел драйвера
echo Сборка StorPortOptimizer.sys...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" ^
    "KernelDriver\StorPortOptimizer.c"

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать StorPortOptimizer.c!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:StorPortDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\StorPortOptimizer.sys" ^
    StorPortOptimizer.obj ntoskrnl.lib hal.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать StorPortOptimizer.sys!
    pause
    exit /b 1
)

echo StorPortOptimizer.sys успешно собран: bin\x64\Release\StorPortOptimizer.sys

:: Сборка пользовательской DLL
echo Сборка StorPortOptimizer.dll...
cl.exe /LD /EHsc /O2 /MT ^
    /I"AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AdvancedOptimizations\StorPortOptimizer.cpp" ^
    /Fe:"bin\x64\Release\StorPortOptimizer.dll" ^
    /link kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось собрать StorPortOptimizer.dll!
    pause
    exit /b 1
)

echo StorPortOptimizer.dll успешно собран: bin\x64\Release\StorPortOptimizer.dll

echo ========================================
echo Сборка StorPortOptimizer кернел драйвера ЗАВЕРШЕНА!
echo ========================================
pause
