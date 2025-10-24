@echo off
chcp 65001 >nul
echo ========================================
echo AUTOTWEAK ULTIMATE AUTO-OPTIMIZATION
echo Запуск автооптимизации системы
echo ========================================

:: Проверяем наличие исполняемого файла
if not exist "AutoOptimization.exe" (
    echo ОШИБКА: Файл AutoOptimization.exe не найден!
    echo Сначала выполните сборку: build_auto_optimization.bat
    pause
    exit /b 1
)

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

:: Запускаем автооптимизацию
echo Запускаем автооптимизацию...
echo.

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



