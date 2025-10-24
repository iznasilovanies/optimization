@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Uninstall Drivers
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
echo WARNING: This will remove all AUTOTWEAK Ultimate Real drivers!
echo.
echo Press any key to continue or close this window to cancel...
pause

echo.
echo Stopping and removing AUTOTWEAK Ultimate Real Drivers...
echo.

echo [1/17] Removing UltimateKernelDriver...
sc stop "UltimateKernelDriver" >nul 2>&1
sc delete "UltimateKernelDriver" >nul 2>&1

echo [2/17] Removing RealKernelOptimizer...
sc stop "RealKernelOptimizer" >nul 2>&1
sc delete "RealKernelOptimizer" >nul 2>&1

echo [3/17] Removing HeteroSchedulerDriver...
sc stop "HeteroSchedulerDriver" >nul 2>&1
sc delete "HeteroSchedulerDriver" >nul 2>&1

echo [4/17] Removing DPCTimerDriver...
sc stop "DPCTimerDriver" >nul 2>&1
sc delete "DPCTimerDriver" >nul 2>&1

echo [5/17] Removing MemoryManagementDriver...
sc stop "MemoryManagementDriver" >nul 2>&1
sc delete "MemoryManagementDriver" >nul 2>&1

echo [6/17] Removing PowerManagementDriver...
sc stop "PowerManagementDriver" >nul 2>&1
sc delete "PowerManagementDriver" >nul 2>&1

echo [7/17] Removing MSROptimizer...
sc stop "MSROptimizer" >nul 2>&1
sc delete "MSROptimizer" >nul 2>&1

echo [8/17] Removing DXGKRNLOptimizer...
sc stop "DXGKRNLOptimizer" >nul 2>&1
sc delete "DXGKRNLOptimizer" >nul 2>&1

echo [9/17] Removing USBControllerOptimizer...
sc stop "USBControllerOptimizer" >nul 2>&1
sc delete "USBControllerOptimizer" >nul 2>&1

echo [10/17] Removing StorPortOptimizer...
sc stop "StorPortOptimizer" >nul 2>&1
sc delete "StorPortOptimizer" >nul 2>&1

echo [11/17] Removing NetworkOptimizer...
sc stop "NetworkOptimizer" >nul 2>&1
sc delete "NetworkOptimizer" >nul 2>&1

echo [12/17] Removing AudioOptimizer...
sc stop "AudioOptimizer" >nul 2>&1
sc delete "AudioOptimizer" >nul 2>&1

echo [13/17] Removing InputOptimizer...
sc stop "InputOptimizer" >nul 2>&1
sc delete "InputOptimizer" >nul 2>&1

echo [14/17] Removing SystemServicesOptimizer...
sc stop "SystemServicesOptimizer" >nul 2>&1
sc delete "SystemServicesOptimizer" >nul 2>&1

echo [15/17] Removing BIOSOptimizer...
sc stop "BIOSOptimizer" >nul 2>&1
sc delete "BIOSOptimizer" >nul 2>&1

echo [16/17] Removing GameModeOptimizer...
sc stop "GameModeOptimizer" >nul 2>&1
sc delete "GameModeOptimizer" >nul 2>&1

echo [17/17] Removing LLGREParameterAnalyzer...
sc stop "LLGREParameterAnalyzer" >nul 2>&1
sc delete "LLGREParameterAnalyzer" >nul 2>&1

echo.
echo Removing driver files...
if exist "C:\AUTOTWEAK\Drivers" rmdir /s /q "C:\AUTOTWEAK\Drivers" >nul 2>&1
if exist "C:\AUTOTWEAK" rmdir /s /q "C:\AUTOTWEAK" >nul 2>&1

echo.
echo ========================================
echo Driver uninstallation complete!
echo ========================================
echo.
echo All AUTOTWEAK Ultimate Real drivers have been removed.
echo.
echo Press any key to exit...
pause
