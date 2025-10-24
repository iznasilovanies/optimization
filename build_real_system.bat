@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real System Build
echo Building REAL System - NO STUBS!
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

echo Building Real System Optimizer...

:: Build Real System Optimizer
cl.exe /LD /EHsc /O2 /MT ^
    /I"AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AdvancedOptimizations\RealSystemOptimizer.cpp" ^
    /Fe:"bin\x64\Release\RealSystemOptimizer.dll" ^
    /link /DEF:"AdvancedOptimizations\RealSystemOptimizer.def" ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build Real System Optimizer!
    pause
    exit /b 1
)

echo Building Real Kernel Driver...

:: Build Real Kernel Driver
call build_real_kernel_driver.bat
if errorlevel 1 (
    echo ERROR: Failed to build Real Kernel Driver!
    pause
    exit /b 1
)

echo ========================================
echo Real System Build Complete!
echo ========================================
echo.
echo Files created:
echo - RealSystemOptimizer.dll
echo - RealKernelOptimizer.sys
echo.
echo REAL optimizations implemented:
echo - Direct memory manipulation of system structures
echo - Real MSR register operations
echo - Real interrupt affinity manipulation
echo - Real DPC affinity manipulation
echo - Real timer optimization
echo - Real USB optimization
echo - Real GPU optimization
echo - Real network optimization
echo - Real MMCSS optimization
echo - Real C-States optimization
echo.
echo NO STUBS - ALL REAL KERNEL FUNCTIONS!
echo REBOOT REQUIRED for full effect!
echo ========================================

pause
