@echo off
setlocal

:: Set up the Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

echo ========================================
echo AUTOTWEAK Ultimate Real - Build All Drivers
echo Building ALL Kernel Drivers for Maximum Performance
echo ========================================

set WDK_INC_PATH="C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\km"
set WDK_LIB_PATH="C:\Program Files (x86)\Windows Kits\10\Lib\10.0.22621.0\km\x64"

:: Create output directory
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

echo Building NetworkOptimizer Kernel Driver...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" /I"%WDK_INC_PATH%" ^
    "KernelDriver\NetworkOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile NetworkOptimizer Kernel Driver!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:NetworkDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\NetworkOptimizer.sys" ^
    NetworkOptimizer.obj "%WDK_LIB_PATH%\ntoskrnl.lib" "%WDK_LIB_PATH%\hal.lib"

if errorlevel 1 (
    echo ERROR: Failed to link NetworkOptimizer Kernel Driver!
    pause
    exit /b 1
)

echo NetworkOptimizer Kernel Driver built successfully: bin\x64\Release\NetworkOptimizer.sys

echo Building AudioOptimizer Kernel Driver...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" /I"%WDK_INC_PATH%" ^
    "KernelDriver\AudioOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile AudioOptimizer Kernel Driver!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:AudioDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\AudioOptimizer.sys" ^
    AudioOptimizer.obj "%WDK_LIB_PATH%\ntoskrnl.lib" "%WDK_LIB_PATH%\hal.lib"

if errorlevel 1 (
    echo ERROR: Failed to link AudioOptimizer Kernel Driver!
    pause
    exit /b 1
)

echo AudioOptimizer Kernel Driver built successfully: bin\x64\Release\AudioOptimizer.sys

echo Building InputOptimizer Kernel Driver...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" /I"%WDK_INC_PATH%" ^
    "KernelDriver\InputOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile InputOptimizer Kernel Driver!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:InputDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\InputOptimizer.sys" ^
    InputOptimizer.obj "%WDK_LIB_PATH%\ntoskrnl.lib" "%WDK_LIB_PATH%\hal.lib"

if errorlevel 1 (
    echo ERROR: Failed to link InputOptimizer Kernel Driver!
    pause
    exit /b 1
)

echo InputOptimizer Kernel Driver built successfully: bin\x64\Release\InputOptimizer.sys

echo Building SystemServicesOptimizer Kernel Driver...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" /I"%WDK_INC_PATH%" ^
    "KernelDriver\SystemServicesOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile SystemServicesOptimizer Kernel Driver!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:SystemServicesDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\SystemServicesOptimizer.sys" ^
    SystemServicesOptimizer.obj "%WDK_LIB_PATH%\ntoskrnl.lib" "%WDK_LIB_PATH%\hal.lib"

if errorlevel 1 (
    echo ERROR: Failed to link SystemServicesOptimizer Kernel Driver!
    pause
    exit /b 1
)

echo SystemServicesOptimizer Kernel Driver built successfully: bin\x64\Release\SystemServicesOptimizer.sys

echo Building BIOSOptimizer Kernel Driver...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" /I"%WDK_INC_PATH%" ^
    "KernelDriver\BIOSOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile BIOSOptimizer Kernel Driver!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:BIOSDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\BIOSOptimizer.sys" ^
    BIOSOptimizer.obj "%WDK_LIB_PATH%\ntoskrnl.lib" "%WDK_LIB_PATH%\hal.lib"

if errorlevel 1 (
    echo ERROR: Failed to link BIOSOptimizer Kernel Driver!
    pause
    exit /b 1
)

echo BIOSOptimizer Kernel Driver built successfully: bin\x64\Release\BIOSOptimizer.sys

echo Building GameModeOptimizer Kernel Driver...
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" /I"%WDK_INC_PATH%" ^
    "KernelDriver\GameModeOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile GameModeOptimizer Kernel Driver!
    pause
    exit /b 1
)

link.exe /DRIVER /ENTRY:GameModeDriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\GameModeOptimizer.sys" ^
    GameModeOptimizer.obj "%WDK_LIB_PATH%\ntoskrnl.lib" "%WDK_LIB_PATH%\hal.lib"

if errorlevel 1 (
    echo ERROR: Failed to link GameModeOptimizer Kernel Driver!
    pause
    exit /b 1
)

echo GameModeOptimizer Kernel Driver built successfully: bin\x64\Release\GameModeOptimizer.sys

echo ========================================
echo ALL Kernel Drivers Build COMPLETE!
echo ========================================
echo.
echo Built drivers:
echo - NetworkOptimizer.sys
echo - AudioOptimizer.sys
echo - InputOptimizer.sys
echo - SystemServicesOptimizer.sys
echo - BIOSOptimizer.sys
echo - GameModeOptimizer.sys
echo.
echo All drivers are located in: bin\x64\Release\
echo ========================================
pause