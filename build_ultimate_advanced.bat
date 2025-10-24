@echo off
echo ========================================
echo AUTOTWEAK Ultimate Advanced Build
echo Building Complete Advanced System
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

:: Build Advanced System Optimizer first
call build_advanced_optimizations.bat
if errorlevel 1 (
    echo ERROR: Failed to build Advanced System Optimizer!
    pause
    exit /b 1
)

echo Building AUTOTWEAK Ultimate Advanced...

:: Compile main program
cl.exe /EHsc /O2 /MT ^
    /I"AUTOTWEAK_Ultimate_Real\AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AUTOTWEAK_Ultimate_Real\AUTOTWEAK_Ultimate_Advanced.cpp" ^
    /Fe:"AUTOTWEAK_Ultimate_Real\bin\x64\Release\AUTOTWEAK_Ultimate_Advanced.exe" ^
    /link kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build AUTOTWEAK Ultimate Advanced!
    pause
    exit /b 1
)

:: Copy DLL to output directory
copy "AUTOTWEAK_Ultimate_Real\bin\x64\Release\AdvancedSystemOptimizer.dll" "AUTOTWEAK_Ultimate_Real\bin\x64\Release\" >nul

echo ========================================
echo AUTOTWEAK Ultimate Advanced Build Complete!
echo ========================================
echo.
echo Files created:
echo - AUTOTWEAK_Ultimate_Advanced.exe
echo - AdvancedSystemOptimizer.dll
echo - AdvancedKernelOptimizer.sys
echo.
echo Advanced optimizations included:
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
echo Based on L0W LΛTENCY GΛM1NG research!
echo REBOOT REQUIRED for full effect!
echo ========================================

pause

