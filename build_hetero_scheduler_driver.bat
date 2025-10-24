@echo off
setlocal

:: Настройка среды Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Hetero Scheduler Driver Build
echo Сборка HeteroSchedulerDriver кернел драйвера
echo ========================================

:: Сборка HeteroSchedulerDriver кернел драйвера
echo Сборка HeteroSchedulerDriver.sys...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" ^
    "KernelDriver\HeteroSchedulerDriver.c"

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать HeteroSchedulerDriver.c!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:HeteroDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\HeteroSchedulerDriver.sys" ^
    HeteroSchedulerDriver.obj ntoskrnl.lib hal.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать HeteroSchedulerDriver.sys!
    pause
    exit /b 1
)

echo HeteroSchedulerDriver.sys успешно собран: bin\x64\Release\HeteroSchedulerDriver.sys

:: Сборка пользовательской DLL
echo Сборка HeteroSchedulerDriver.dll...
cl.exe /LD /EHsc /O2 /MT ^
    /I"AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AdvancedOptimizations\HeteroSchedulerDriver.cpp" ^
    /Fe:"bin\x64\Release\HeteroSchedulerDriver.dll" ^
    /link kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось собрать HeteroSchedulerDriver.dll!
    pause
    exit /b 1
)

echo HeteroSchedulerDriver.dll успешно собран: bin\x64\Release\HeteroSchedulerDriver.dll

echo ========================================
echo Сборка HeteroSchedulerDriver кернел драйвера ЗАВЕРШЕНА!
echo ========================================
pause
