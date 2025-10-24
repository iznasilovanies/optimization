@echo off
setlocal

echo ========================================
echo AUTOTWEAK Ultimate Real - Driver Check
echo Checking all drivers via SC QUERY
echo ========================================
echo.

echo Checking drivers status...
echo.

REM Список драйверов для проверки
set "drivers[0]=UltimateKernelDriver"
set "drivers[1]=RealKernelOptimizer"
set "drivers[2]=HeteroSchedulerDriver"
set "drivers[3]=DPCTimerDriver"
set "drivers[4]=MemoryManagementDriver"
set "drivers[5]=PowerManagementDriver"
set "drivers[6]=MSROptimizer"
set "drivers[7]=DXGKRNLOptimizer"
set "drivers[8]=USBControllerOptimizer"
set "drivers[9]=StorPortOptimizer"
set "drivers[10]=NetworkOptimizer"
set "drivers[11]=AudioOptimizer"
set "drivers[12]=InputOptimizer"
set "drivers[13]=SystemServicesOptimizer"
set "drivers[14]=BIOSOptimizer"
set "drivers[15]=GameModeOptimizer"
set "drivers[16]=LLGREParameterAnalyzer"

REM Проверяем каждый драйвер
for /L %%i in (0,1,16) do (
    call set "driver=%%drivers[%%i]%%"
    echo Checking %%driver%%...
    
    REM Выполняем sc query
    sc query "%%driver%%" >nul 2>&1
    if errorlevel 1 (
        echo   ❌ %%driver%% - Service not found
    ) else (
        echo   ✅ %%driver%% - Service found
    )
    echo.
)

echo ========================================
echo Driver check complete!
echo ========================================
echo.

REM Показываем детальную информацию о найденных драйверах
echo Detailed driver information:
echo.

for /L %%i in (0,1,16) do (
    call set "driver=%%drivers[%%i]%%"
    
    REM Проверяем, существует ли драйвер
    sc query "%%driver%%" >nul 2>&1
    if not errorlevel 1 (
        echo === %%driver%% ===
        sc query "%%driver%%"
        echo.
    )
)

echo ========================================
echo Press any key to exit...
pause
