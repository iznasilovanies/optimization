@echo off
chcp 65001 >nul

:: Переходим в папку со скриптом
cd /d "%~dp0"

echo ========================================
echo AUTOTWEAK ULTIMATE REAL - ПОЛНЫЙ ЗАПУСК
echo Запуск системы автооптимизации
echo ========================================

:: Проверяем права администратора
net session >nul 2>&1
if errorlevel 1 (
    echo ОШИБКА: Требуются права администратора!
    echo Запустите этот скрипт от имени администратора.
    pause
    exit /b 1
)

echo Права администратора подтверждены.
echo.

:: Переходим в папку AutoOptimization
cd AutoOptimization

:: Проверяем наличие исполняемого файла
if not exist "AutoOptimization.exe" (
    echo ОШИБКА: Файл AutoOptimization.exe не найден!
    echo Сначала выполните сборку: build_complete.bat
    pause
    exit /b 1
)

echo Запускаем автооптимизацию...
echo.

:: Запускаем автооптимизацию
AutoOptimization.exe

echo.
echo ========================================
echo АВТООПТИМИЗАЦИЯ ЗАВЕРШЕНА
echo ========================================
echo.
echo Проверьте файл optimization_report.txt для получения подробного отчета.
echo.
echo Нажмите любую клавишу для выхода...
pause >nul



