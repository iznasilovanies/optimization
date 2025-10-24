@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Compile Fixed Version with Libraries
echo ========================================
echo.

REM Настраиваем окружение Visual Studio
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

echo.
echo Compiling AutoOptimization_Fixed.cpp with required libraries...
echo.

REM Создаем директорию bin\x64\Release если не существует
if not exist "bin\x64\Release" mkdir "bin\x64\Release"

REM Компилируем программу с библиотеками
cl.exe /EHsc /std:c++17 ".\AutoOptimization_Fixed.cpp" /Fe:"bin\x64\Release\AutoOptimization_Fixed.exe" /link /SUBSYSTEM:CONSOLE advapi32.lib kernel32.lib

if %errorLevel% == 0 (
    echo [SUCCESS] Compilation completed successfully!
    echo.
    echo Program built: bin\x64\Release\AutoOptimization_Fixed.exe
    echo.
    echo Features included:
    echo - Auto-download all 17 drivers
    echo - Install drivers as Windows services
    echo - Start drivers automatically
    echo - Check driver status via sc query
    echo - Apply all optimizations
    echo - Real registry manipulation
    echo - System analysis
    echo - Fixed Unicode compilation errors
    echo - Linked with required libraries
    echo.
    echo ========================================
    echo READY TO RUN!
    echo ========================================
    echo.
    echo To run the program:
    echo bin\x64\Release\AutoOptimization_Fixed.exe
    echo.
) else (
    echo [ERROR] Compilation failed!
    echo Please check the error messages above.
    echo.
)

echo ========================================
echo Compilation complete!
echo ========================================
echo.
echo Press any key to exit...
pause
