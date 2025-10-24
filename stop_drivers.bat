@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Stop Drivers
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
echo Stopping AUTOTWEAK Ultimate Real Drivers...
echo.

echo [1/17] Stopping UltimateKernelDriver...
sc stop "UltimateKernelDriver"

echo [2/17] Stopping RealKernelOptimizer...
sc stop "RealKernelOptimizer"

echo [3/17] Stopping HeteroSchedulerDriver...
sc stop "HeteroSchedulerDriver"

echo [4/17] Stopping DPCTimerDriver...
sc stop "DPCTimerDriver"

echo [5/17] Stopping MemoryManagementDriver...
sc stop "MemoryManagementDriver"

echo [6/17] Stopping PowerManagementDriver...
sc stop "PowerManagementDriver"

echo [7/17] Stopping MSROptimizer...
sc stop "MSROptimizer"

echo [8/17] Stopping DXGKRNLOptimizer...
sc stop "DXGKRNLOptimizer"

echo [9/17] Stopping USBControllerOptimizer...
sc stop "USBControllerOptimizer"

echo [10/17] Stopping StorPortOptimizer...
sc stop "StorPortOptimizer"

echo [11/17] Stopping NetworkOptimizer...
sc stop "NetworkOptimizer"

echo [12/17] Stopping AudioOptimizer...
sc stop "AudioOptimizer"

echo [13/17] Stopping InputOptimizer...
sc stop "InputOptimizer"

echo [14/17] Stopping SystemServicesOptimizer...
sc stop "SystemServicesOptimizer"

echo [15/17] Stopping BIOSOptimizer...
sc stop "BIOSOptimizer"

echo [16/17] Stopping GameModeOptimizer...
sc stop "GameModeOptimizer"

echo [17/17] Stopping LLGREParameterAnalyzer...
sc stop "LLGREParameterAnalyzer"

echo.
echo ========================================
echo Driver stop complete!
echo ========================================
echo.
echo All drivers have been stopped.
echo.
echo Press any key to exit...
pause
