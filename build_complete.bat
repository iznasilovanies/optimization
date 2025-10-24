@echo off
chcp 65001 >nul

:: Переходим в папку со скриптом
cd /d "%~dp0"

echo ========================================
echo AUTOTWEAK ULTIMATE REAL - ПОЛНАЯ СБОРКА
echo Сборка системы автооптимизации + драйвер
echo ========================================
echo Текущая папка: %CD%

:: Проверяем наличие Visual Studio
if not exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" (
    if not exist "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe" (
        if not exist "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
            echo ОШИБКА: Visual Studio 2022 не найдена!
            echo Установите Visual Studio 2022 с компонентами C++ и WDK
            pause
            exit /b 1
        )
    )
)

:: Устанавливаем переменные среды для Visual Studio
call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul
if errorlevel 1 call "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" 2>nul
if errorlevel 1 call "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" 2>nul

:: Проверяем связанность установки переменных
if errorlevel 1 (
    echo ОШИБКА: Не удалось установить переменные среды Visual Studio!
    pause
    exit /b 1
)

echo Переменные среды Visual Studio установлены успешно.

:: Создаем папки для сборки
if not exist "bin" mkdir bin
if not exist "bin\x64" mkdir bin\x64
if not exist "bin\x64\Release" mkdir bin\x64\Release

echo Начинаем сборку полного проекта...

:: Собираем пользовательское приложение
echo ========================================
echo СБОРКА ПОЛЬЗОВАТЕЛЬСКОГО ПРИЛОЖЕНИЯ
echo ========================================
msbuild AutoOptimization.sln /p:Configuration=Release /p:Platform=x64 /verbosity:minimal

if errorlevel 1 (
    echo ОШИБКА: Сборка пользовательского приложения не удалась!
    pause
    exit /b 1
)

echo Пользовательское приложение собрано успешно!

:: Проверяем наличие WDK для сборки драйвера
if not exist "%ProgramFiles(x86)%\Windows Kits\10\bin\x64\signtool.exe" (
    echo ПРЕДУПРЕЖДЕНИЕ: Windows Driver Kit (WDK) не найден!
    echo Драйвер не будет собран. Установите WDK для полной функциональности.
    echo.
    echo Пользовательское приложение готово к использованию.
    goto :user_app_ready
)

:: Собираем kernel driver
echo ========================================
echo СБОРКА KERNEL DRIVER
echo ========================================
msbuild KernelDriver\KernelDriver.vcxproj /p:Configuration=Release /p:Platform=x64 /verbosity:minimal

if errorlevel 1 (
    echo ПРЕДУПРЕЖДЕНИЕ: Сборка kernel driver не удалась!
    echo Пользовательское приложение готово к использованию без драйвера.
    goto :user_app_ready
)

echo Kernel driver собран успешно!

:user_app_ready
:: Проверяем наличие исполняемого файла пользовательского приложения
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

:: Проверяем наличие драйвера
if exist "bin\x64\Release\KernelDriver.sys" (
    echo ✅ Kernel driver создан: bin\x64\Release\KernelDriver.sys
    copy "bin\x64\Release\KernelDriver.sys" "AUTOTWEAKDriver.sys" >nul
    echo ✅ Драйвер скопирован в корневую папку: AUTOTWEAKDriver.sys
) else (
    echo ⚠️ Kernel driver не найден (требуется WDK)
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



