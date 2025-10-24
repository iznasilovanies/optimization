@echo off
echo ========================================
echo AUTOTWEAK Ultimate Real - Simple Driver Check
echo ========================================
echo.

echo Checking drivers via SC QUERY...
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
echo Driver check complete!
echo ========================================
echo.
echo Press any key to exit...
pause
