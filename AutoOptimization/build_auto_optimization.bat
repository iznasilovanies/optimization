@echo off
chcp 65001 >nul

:: Переходим в папку со скриптом
cd /d "%~dp0"

echo ========================================
echo AUTOTWEAK ULTIMATE AUTO-OPTIMIZATION
echo Сборка системы автооптимизации
echo ========================================
echo Текущая папка: %CD%

:: Проверяем наличие Visual Studio
if not exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" (
    if not exist "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe" (
        if not exist "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
            echo ОШИБКА: Visual Studio 2022 не найдена!
            echo Установите Visual Studio 2022 с компонентами C++
            pause
            exit /b 1
        )
    )
)

:: Устанавливаем переменные среды для Visual Studio
call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul
if errorlevel 1 call "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" 2>nul
if errorlevel 1 call "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" 2>nul

:: Проверяем успешность установки переменных
if errorlevel 1 (
    echo ОШИБКА: Не удалось установить переменные среды Visual Studio!
    pause
    exit /b 1
)

echo Переменные среды Visual Studio установлены успешно.

:: Создаем папку для сборки
if not exist "bin" mkdir bin
if not exist "bin\x64" mkdir bin\x64
if not exist "bin\x64\Release" mkdir bin\x64\Release

echo Начинаем сборку автооптимизации...

:: Проверяем наличие файла проекта
if not exist "AutoOptimization.sln" (
    echo ОШИБКА: Файл проекта AutoOptimization.sln не найден!
    echo Текущая папка: %CD%
    dir *.sln
    pause
    exit /b 1
)

:: Собираем проект
echo Собираем проект: AutoOptimization.sln
msbuild AutoOptimization.sln /p:Configuration=Release /p:Platform=x64 /verbosity:minimal

if errorlevel 1 (
    echo ОШИБКА: Сборка не удалась!
    pause
    exit /b 1
)

echo Сборка завершена успешно!

:: Проверяем наличие исполняемого файла
if exist "bin\x64\Release\AutoOptimization.exe" (
    echo ✅ Исполняемый файл создан: bin\x64\Release\AutoOptimization.exe
    
    :: Копируем в корневую папку для удобства
    copy "bin\x64\Release\AutoOptimization.exe" "AutoOptimization.exe" >nul
    echo ✅ Файл скопирован в корневую папку: AutoOptimization.exe
    
    :: Показываем информацию о файле
    echo.
    echo === ИНФОРМАЦИЯ О ФАЙЛЕ ===
    dir "AutoOptimization.exe"
    echo =========================
    
) else (
    echo ❌ ОШИБКА: Исполняемый файл не найден!
    pause
    exit /b 1
)

echo.
echo ========================================
echo СБОРКА ЗАВЕРШЕНА УСПЕШНО!
echo ========================================
echo.
echo Для запуска автооптимизации:
echo 1. Запустите AutoOptimization.exe от имени администратора
echo 2. Программа автоматически проанализирует систему
echo 3. Применит оптимальные настройки
echo 4. Создаст отчет об оптимизации
echo.
echo Нажмите любую клавишу для выхода...
pause >nul
