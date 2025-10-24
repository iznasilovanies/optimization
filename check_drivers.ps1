# AUTOTWEAK Ultimate Real - Driver Check PowerShell Script
# Checking all drivers via SC QUERY

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "AUTOTWEAK Ultimate Real - Driver Check" -ForegroundColor Cyan
Write-Host "Checking all drivers via SC QUERY" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Список драйверов для проверки
$drivers = @(
    "UltimateKernelDriver",
    "RealKernelOptimizer",
    "HeteroSchedulerDriver",
    "DPCTimerDriver",
    "MemoryManagementDriver",
    "PowerManagementDriver",
    "MSROptimizer",
    "DXGKRNLOptimizer",
    "USBControllerOptimizer",
    "StorPortOptimizer",
    "NetworkOptimizer",
    "AudioOptimizer",
    "InputOptimizer",
    "SystemServicesOptimizer",
    "BIOSOptimizer",
    "GameModeOptimizer",
    "LLGREParameterAnalyzer"
)

Write-Host "Checking drivers status..." -ForegroundColor Yellow
Write-Host ""

$foundDrivers = 0
$totalDrivers = $drivers.Count

# Проверяем каждый драйвер
foreach ($driver in $drivers) {
    Write-Host "Checking $driver..." -ForegroundColor White
    
    try {
        # Выполняем sc query
        $result = sc query $driver 2>$null
        if ($LASTEXITCODE -eq 0) {
            Write-Host "  ✅ $driver - Service found" -ForegroundColor Green
            $foundDrivers++
        } else {
            Write-Host "  ❌ $driver - Service not found" -ForegroundColor Red
        }
    } catch {
        Write-Host "  ❌ $driver - Error checking service" -ForegroundColor Red
    }
    Write-Host ""
}

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Driver check complete!" -ForegroundColor Cyan
Write-Host "Found: $foundDrivers / $totalDrivers drivers" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Показываем детальную информацию о найденных драйверах
Write-Host "Detailed driver information:" -ForegroundColor Yellow
Write-Host ""

foreach ($driver in $drivers) {
    try {
        # Проверяем, существует ли драйвер
        $result = sc query $driver 2>$null
        if ($LASTEXITCODE -eq 0) {
            Write-Host "=== $driver ===" -ForegroundColor Magenta
            sc query $driver
            Write-Host ""
        }
    } catch {
        # Игнорируем ошибки
    }
}

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Press any key to exit..." -ForegroundColor Cyan
Read-Host
