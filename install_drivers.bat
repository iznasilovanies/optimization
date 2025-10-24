@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Driver Installation
echo ========================================
echo.

REM Проверяем права администратора
net session >nul 2>&1
if %errorLevel% == 0 (
    echo [OK] Running as Administrator
) else (
    echo [ERROR] This script must be run as Administrator!
    echo Right-click and select "Run as administrator"
    pause
    exit /b 1
)

echo.
echo Installing AUTOTWEAK Ultimate Real Drivers...
echo.

REM Создаем директорию для драйверов
if not exist "C:\AUTOTWEAK\Drivers" mkdir "C:\AUTOTWEAK\Drivers"

REM Копируем драйверы в системную директорию
echo Copying drivers to system directory...
copy "bin\x64\Release\*.sys" "C:\AUTOTWEAK\Drivers\" >nul 2>&1

REM Устанавливаем каждый драйвер как сервис
echo.
echo Installing drivers as Windows services...

echo [1/17] Installing UltimateKernelDriver...
sc create "UltimateKernelDriver" binPath= "C:\AUTOTWEAK\Drivers\UltimateKernelDriver.sys" type= kernel start= demand
sc description "UltimateKernelDriver" "AUTOTWEAK Ultimate Real - Ultimate Kernel Driver"

echo [2/17] Installing RealKernelOptimizer...
sc create "RealKernelOptimizer" binPath= "C:\AUTOTWEAK\Drivers\RealKernelOptimizer.sys" type= kernel start= demand
sc description "RealKernelOptimizer" "AUTOTWEAK Ultimate Real - Real Kernel Optimizer"

echo [3/17] Installing HeteroSchedulerDriver...
sc create "HeteroSchedulerDriver" binPath= "C:\AUTOTWEAK\Drivers\HeteroSchedulerDriver.sys" type= kernel start= demand
sc description "HeteroSchedulerDriver" "AUTOTWEAK Ultimate Real - Heterogeneous Scheduler Driver"

echo [4/17] Installing DPCTimerDriver...
sc create "DPCTimerDriver" binPath= "C:\AUTOTWEAK\Drivers\DPCTimerDriver.sys" type= kernel start= demand
sc description "DPCTimerDriver" "AUTOTWEAK Ultimate Real - DPC Timer Driver"

echo [5/17] Installing MemoryManagementDriver...
sc create "MemoryManagementDriver" binPath= "C:\AUTOTWEAK\Drivers\MemoryManagementDriver.sys" type= kernel start= demand
sc description "MemoryManagementDriver" "AUTOTWEAK Ultimate Real - Memory Management Driver"

echo [6/17] Installing PowerManagementDriver...
sc create "PowerManagementDriver" binPath= "C:\AUTOTWEAK\Drivers\PowerManagementDriver.sys" type= kernel start= demand
sc description "PowerManagementDriver" "AUTOTWEAK Ultimate Real - Power Management Driver"

echo [7/17] Installing MSROptimizer...
sc create "MSROptimizer" binPath= "C:\AUTOTWEAK\Drivers\MSROptimizer.sys" type= kernel start= demand
sc description "MSROptimizer" "AUTOTWEAK Ultimate Real - MSR Optimizer"

echo [8/17] Installing DXGKRNLOptimizer...
sc create "DXGKRNLOptimizer" binPath= "C:\AUTOTWEAK\Drivers\DXGKRNLOptimizer.sys" type= kernel start= demand
sc description "DXGKRNLOptimizer" "AUTOTWEAK Ultimate Real - DirectX Graphics Kernel Optimizer"

echo [9/17] Installing USBControllerOptimizer...
sc create "USBControllerOptimizer" binPath= "C:\AUTOTWEAK\Drivers\USBControllerOptimizer.sys" type= kernel start= demand
sc description "USBControllerOptimizer" "AUTOTWEAK Ultimate Real - USB Controller Optimizer"

echo [10/17] Installing StorPortOptimizer...
sc create "StorPortOptimizer" binPath= "C:\AUTOTWEAK\Drivers\StorPortOptimizer.sys" type= kernel start= demand
sc description "StorPortOptimizer" "AUTOTWEAK Ultimate Real - Storage Port Optimizer"

echo [11/17] Installing NetworkOptimizer...
sc create "NetworkOptimizer" binPath= "C:\AUTOTWEAK\Drivers\NetworkOptimizer.sys" type= kernel start= demand
sc description "NetworkOptimizer" "AUTOTWEAK Ultimate Real - Network Optimizer"

echo [12/17] Installing AudioOptimizer...
sc create "AudioOptimizer" binPath= "C:\AUTOTWEAK\Drivers\AudioOptimizer.sys" type= kernel start= demand
sc description "AudioOptimizer" "AUTOTWEAK Ultimate Real - Audio Optimizer"

echo [13/17] Installing InputOptimizer...
sc create "InputOptimizer" binPath= "C:\AUTOTWEAK\Drivers\InputOptimizer.sys" type= kernel start= demand
sc description "InputOptimizer" "AUTOTWEAK Ultimate Real - Input Optimizer"

echo [14/17] Installing SystemServicesOptimizer...
sc create "SystemServicesOptimizer" binPath= "C:\AUTOTWEAK\Drivers\SystemServicesOptimizer.sys" type= kernel start= demand
sc description "SystemServicesOptimizer" "AUTOTWEAK Ultimate Real - System Services Optimizer"

echo [15/17] Installing BIOSOptimizer...
sc create "BIOSOptimizer" binPath= "C:\AUTOTWEAK\Drivers\BIOSOptimizer.sys" type= kernel start= demand
sc description "BIOSOptimizer" "AUTOTWEAK Ultimate Real - BIOS Optimizer"

echo [16/17] Installing GameModeOptimizer...
sc create "GameModeOptimizer" binPath= "C:\AUTOTWEAK\Drivers\GameModeOptimizer.sys" type= kernel start= demand
sc description "GameModeOptimizer" "AUTOTWEAK Ultimate Real - Game Mode Optimizer"

echo [17/17] Installing LLGREParameterAnalyzer...
sc create "LLGREParameterAnalyzer" binPath= "C:\AUTOTWEAK\Drivers\LLGREParameterAnalyzer.sys" type= kernel start= demand
sc description "LLGREParameterAnalyzer" "AUTOTWEAK Ultimate Real - Low Latency Gaming Real-time Enhancement Parameter Analyzer"

echo.
echo ========================================
echo Driver installation complete!
echo ========================================
echo.
echo All 17 drivers have been installed as Windows services.
echo They are set to start on demand (not automatically).
echo.
echo To start a driver, use: sc start [DriverName]
echo To stop a driver, use: sc stop [DriverName]
echo To check status, use: sc query [DriverName]
echo.
echo Press any key to exit...
pause
