@echo off
echo ========================================
echo AUTOTWEAK LLG-RE Parameter Analyzer Build
echo Building REAL LLG-RE Analyzer - NO STUBS!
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

echo Building LLG-RE Parameter Analyzer...

:: Build LLG-RE Parameter Analyzer
cl.exe /LD /EHsc /O2 /MT ^
    /I"AdvancedOptimizations" ^
    /DUNICODE /D_UNICODE ^
    "AdvancedOptimizations\LLGREParameterAnalyzer.cpp" ^
    /Fe:"bin\x64\Release\LLGREParameterAnalyzer.dll" ^
    /link /DEF:"AdvancedOptimizations\LLGREParameterAnalyzer.def" ^
    kernel32.lib advapi32.lib user32.lib

if errorlevel 1 (
    echo ERROR: Failed to build LLG-RE Parameter Analyzer!
    pause
    exit /b 1
)

echo Building LLG-RE Kernel Driver...

:: Build LLG-RE Kernel Driver
cl.exe /c /kernel /GS- /Gy /Gz /Zp8 /W3 /WX- /Ox /Oi /Ot /Oy /GL /DUNICODE /D_UNICODE ^
    /I"KernelDriver" ^
    "KernelDriver\LLGREParameterAnalyzer.c"

if errorlevel 1 (
    echo ERROR: Failed to compile LLG-RE Kernel Driver!
    pause
    exit /b 1
)

:: Link LLG-RE Kernel Driver
link.exe<｜place▁holder▁no▁778｜> /DRIVER /ENTRY:DriverEntry /SUBSYSTEM:NATIVE /MACHINE:X64 /OUT:"bin\x64\Release\LLGREParameterAnalyzer.sys" ^
    LLGREParameterAnalyzer.obj ntoskrnl.lib hal.lib

if errorlevel 1 (
    echo ERROR: Failed to link LLG-RE Kernel Driver!
    pause
    exit /b 1
)

:: Clean up object files
del LLGREParameterAnalyzer.obj 2>nul

echo ========================================
echo LLG-RE Parameter Analyzer Build Complete!
echo ========================================
echo.
echo Files created:
echo - LLGREParameterAnalyzer.dll
echo - LLGREParameterAnalyzer.sys
echo.
echo LLG-RE techniques implemented:
echo - Find parameters without symbols
echo - Search parameter values in memory
echo - Read kernel structures
echo - Write kernel structures
echo - Analyze module memory
echo - Get module base addresses
echo - Dump module memory
echo - Find parameters by value
echo.
echo NO STUBS - ALL REAL LLG-RE FUNCTIONS!
echo Based on L0W LΛTENCY GΛM1NG research!
echo ========================================

pause

