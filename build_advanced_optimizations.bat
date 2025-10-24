@echo off
echo ========================================
echo AUTOTWEAK Ultimate Advanced Optimizations
echo Building Advanced System Optimizer
echo ========================================

:: Set up build environment
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat" 2>nul
if errorlevel 1 (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul
    if errorlevel 1 (
        call "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" 2>nul
        if errorlevel 1 (
            call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul
            if errorlevel 1 (
                echo ERROR: Visual Studio not found!
                pause
                exit /b 1
            )
        )
    )
)

echo Building Advanced System Optimizer...

:: Compile Advanced System Optimizer
cl.exe /LD /EHsc /O2 /MT ^
    /I"AUTOTWEAK_Ultimate_Real\AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AUTOTWEAK_Ultimate_Real\AdvancedOptimizations\AdvancedSystemOptimizer.cpp" ^
    /Fe:"AUTOTWEAK_Ultimate_Real\bin\x64\Release\AdvancedSystemOptimizer.dll" ^
    /link /DEF:"AUTOTWEAK_Ultimate_Real\AdvancedOptimizations\AdvancedSystemOptimizer.def" ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build Advanced System Optimizer!
    pause
    exit /b 1
)

echo Building Advanced Kernel Driver...

:: Compile Advanced Kernel Driver
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"AUTOTWEAK_Ultimate_Real\KernelDriver" ^
    "AUTOTWEAK_Ultimate_Real\KernelDriver\AdvancedKernelOptimizer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile Advanced Kernel Driver!
    pause
    exit /b 1
)

:: Link Advanced Kernel Driver
link.exe /DRIVER /ENTRY:DriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"AUTOTWEAK_Ultimate_Real\bin\x64\Release\AdvancedKernelOptimizer.sys" ^
    AdvancedKernelOptimizer.obj ntoskrnl.lib hal.lib

if errorlevel 1 (
    echo ERROR: Failed to link Advanced Kernel Driver!
    pause
    exit /b 1
)

:: Clean up object files
del AdvancedKernelOptimizer.obj 2>nul

echo ========================================
echo Advanced Optimizations Build Complete!
echo ========================================
echo.
echo Files created:
echo - AdvancedSystemOptimizer.dll
echo - AdvancedKernelOptimizer.sys
echo.
echo Advanced optimizations include:
echo - Win32PrioritySeparation optimization (0x24)
echo - MMCSS with NetworkThrottlingIndex control
echo - HAGS (Hardware-Accelerated GPU Scheduling)
echo - FSO/FSE optimization
echo - USB controller optimization
echo - Advanced timer optimizations
echo - System timer interrupt optimization
echo - DWM and CSRSS optimization
echo - GameInput services optimization
echo - C-States optimization
echo.
echo REBOOT REQUIRED for full effect!
echo ========================================

pause

