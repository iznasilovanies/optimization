@echo off
setlocal

:: Настройка среды Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK DXGKRNL Driver Build
echo Сборка DXGKRNL кернел драйвера
echo ========================================

:: Сборка DXGKRNL кернел драйвера
echo Сборка DXGKRNLOptimizer.sys...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" ^
    "KernelDriver\DXGKRNLOptimizer.c"

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать DXGKRNLOptimizer.c!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:DXGKRNLDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\DXGKRNLOptimizer.sys" ^
    DXGKRNLOptimizer.obj ntoskrnl.lib hal.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось скомпилировать DXGKRNLOptimizer.sys!
    pause
    exit /b 1
)

echo DXGKRNLOptimizer.sys успешно собран: bin\x64\Release\DXGKRNLOptimizer.sys

:: Сборка пользовательской DLL
echo Сборка DXGKRNLOptimizer.dll...
cl.exe /LD /EHsc /O2 /MT ^
    /I"AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AdvancedOptimizations\DXGKRNLOptimizer.cpp" ^
    /Fe:"bin\x64\Release\DXGKRNLOptimizer.dll" ^
    /link kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ОШИБКА: Не удалось собрать DXGKRNLOptimizer.dll!
    pause
    exit /b 1
)

echo DXGKRNLOptimizer.dll успешно собран: bin\x64\Release\DXGKRNLOptimizer.dll

echo ========================================
echo Сборка DXGKRNL кернел драйвера ЗАВЕРШЕНА!
echo ========================================
pause
