@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Start Drivers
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
echo Starting AUTOTWEAK Ultimate Real Drivers...
echo.

echo [1/17] Starting UltimateKernelDriver...
sc start "UltimateKernelDriver"

echo [2/17] Starting RealKernelOptimizer...
sc start "RealKernelOptimizer"

echo [3/17] Starting HeteroSchedulerDriver...
sc start "HeteroSchedulerDriver"

echo [4/17] Starting DPCTimerDriver...
sc start "DPCTimerDriver"

echo [5/17] Starting MemoryManagementDriver...
sc start "MemoryManagementDriver"

echo [6/17] Starting PowerManagementDriver...
sc start "PowerManagementDriver"

echo [7/17] Starting MSROptimizer...
sc start "MSROptimizer"

echo [8/17] Starting DXGKRNLOptimizer...
sc start "DXGKRNLOptimizer"

echo [9/17] Starting USBControllerOptimizer...
sc start "USBControllerOptimizer"

echo [10/17] Starting StorPortOptimizer...
sc start "StorPortOptimizer"

echo [11/17] Starting NetworkOptimizer...
sc start "NetworkOptimizer"

echo [12/17] Starting AudioOptimizer...
sc start "AudioOptimizer"

echo [13/17] Starting InputOptimizer...
sc start "InputOptimizer"

echo [14/17] Starting SystemServicesOptimizer...
sc start "SystemServicesOptimizer"

echo [15/17] Starting BIOSOptimizer...
sc start "BIOSOptimizer"

echo [16/17] Starting GameModeOptimizer...
sc start "GameModeOptimizer"

echo [17/17] Starting LLGREParameterAnalyzer...
sc start "LLGREParameterAnalyzer"

echo.
echo ========================================
echo Driver startup complete!
echo ========================================
echo.
echo All drivers have been started.
echo.
echo Press any key to check driver status...
pause

echo.
echo Checking driver status...
echo.

echo UltimateKernelDriver:
sc query "UltimateKernelDriver"
echo.

echo RealKernelOptimizer:
sc query "RealKernelOptimizer"
echo.

echo HeteroSchedulerDriver:
sc query "HeteroSchedulerDriver"
echo.

echo DPCTimerDriver:
sc query "DPCTimerDriver"
echo.

echo MemoryManagementDriver:
sc query "MemoryManagementDriver"
echo.

echo PowerManagementDriver:
sc query "PowerManagementDriver"
echo.

echo MSROptimizer:
sc query "MSROptimizer"
echo.

echo DXGKRNLOptimizer:
sc query "DXGKRNLOptimizer"
echo.

echo USBControllerOptimizer:
sc query "USBControllerOptimizer"
echo.

echo StorPortOptimizer:
sc query "StorPortOptimizer"
echo.

echo NetworkOptimizer:
sc query "NetworkOptimizer"
echo.

echo AudioOptimizer:
sc query "AudioOptimizer"
echo.

echo InputOptimizer:
sc query "InputOptimizer"
echo.

echo SystemServicesOptimizer:
sc query "SystemServicesOptimizer"
echo.

echo BIOSOptimizer:
sc query "BIOSOptimizer"
echo.

echo GameModeOptimizer:
sc query "GameModeOptimizer"
echo.

echo LLGREParameterAnalyzer:
sc query "LLGREParameterAnalyzer"
echo.

echo ========================================
echo Driver status check complete!
echo ========================================
echo.
echo Press any key to exit...
pause
