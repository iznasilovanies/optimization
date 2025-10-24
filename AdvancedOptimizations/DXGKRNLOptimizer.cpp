#include "DXGKRNLOptimizer.h"
#include <iostream>
#include <Windows.h>
#include <string>
#include <winioctl.h>

// Функция для открытия handle к DXGKRNL драйверу
HANDLE OpenDXGKRNLDriver()
{
    HANDLE hDevice = CreateFile(L"\\\\.\\DXGKRNLOptimizer",
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hDevice == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Не удалось открыть DXGKRNL устройство: " << GetLastError() << std::endl;
    }
    return hDevice;
}

// Основная функция для применения всех DXGKRNL оптимизаций
bool ApplyAllDXGKRNLOptimizations()
{
    std::cout << "Применение всех DXGKRNL оптимизаций..." << std::endl;
    bool success = true;

    success &= OptimizeHAGSModeReal();
    success &= OptimizeTDRParametersReal();
    success &= OptimizeGraphicsSchedulerReal();
    success &= OptimizeOverlaySettingsReal();
    success &= OptimizeDisplaySettingsReal();
    success &= OptimizeGPUMemoryReal();

    return success;
}

// Индивидуальные функции DXGKRNL оптимизаций - БЕЗ ЗАГЛУШЕК!

bool OptimizeHAGSModeReal()
{
    HANDLE hDevice = OpenDXGKRNLDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    HAGS_MODE_DATA data;
    data.HwSchMode = 2;                      // Включить HAGS (def 2)
    data.OverrideBlockList = TRUE;           // Разрешить переопределение блэк-листа
    data.TreatExperimentalAsStable = TRUE;   // Использовать экспериментальные функции

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_HAGS_MODE,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось настроить HAGS: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "HAGS настроен для максимальной производительности." << std::endl;
    }
    return result;
}

bool OptimizeTDRParametersReal()
{
    HANDLE hDevice = OpenDXGKRNLDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    TDR_PARAMETERS_DATA data;
    data.TdrDelay = 10;                      // Увеличить TdrDelay для стабильности
    data.TdrDdiDelay = 10;                   // Увеличить TdrDdiDelay
    data.TdrDebugMode = 0;                   // Отключить debug режим
    data.TdrLevel = 3;                       // TdrLevel (def 3)
    data.TdrLimitCount = 10;                 // Увеличить лимит
    data.TdrLimitTime = 120;                 // Увеличить время до 120 секунд

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_TDR_PARAMETERS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось настроить TDR параметры: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "TDR параметры настроены для стабильности." << std::endl;
    }
    return result;
}

bool OptimizeGraphicsSchedulerReal()
{
    HANDLE hDevice = OpenDXGKRNLDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    GRAPHICS_SCHEDULER_DATA data;
    data.QuantumUnit = 15000;                // Уменьшить QuantumUnit для более частого переключения
    data.PreemptionQuantumUnit = 30000;      // Уменьшить PreemptionQuantumUnit
    data.MaxYieldInterval = 8;               // Уменьшить MaxYieldInterval
    data.MinYieldInterval = 4000;            // Уменьшить MinYieldInterval
    data.MaximumAllowedPreemptionDelay = 450; // Уменьшить задержку
    data.ForegroundPriorityBoost = 1;        // Включить boost для переднего плана
    data.AudioDgAutoBoostPriority = 26;      // Повысить приоритет аудио

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_GRAPHICS_SCHEDULER,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать графический планировщик: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Графический планировщик оптимизирован для низкой задержки." << std::endl;
    }
    return result;
}

bool OptimizeOverlaySettingsReal()
{
    HANDLE hDevice = OpenDXGKRNLDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    OVERLAY_SETTINGS_DATA data;
    data.DisableOverlays = FALSE;            // Включить оверлеи для FSO
    data.ForceDirectFlip = TRUE;             // Принудительно включить Direct Flip
    data.ForceSecondaryMPOSupport = TRUE;    // Включить поддержку MPO

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_OVERLAY_SETTINGS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось настроить оверлеи: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Настройки оверлеев оптимизированы для FSO." << std::endl;
    }
    return result;
}

bool OptimizeDisplaySettingsReal()
{
    HANDLE hDevice = OpenDXGKRNLDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    DISPLAY_SETTINGS_DATA data;
    data.MultiMonSupport = 1;                // Включить поддержку мультимониторов
    data.DisableIndependentVidPnVSync = 0;   // Не отключать независимый VSync
    data.ForceVariableRefresh = TRUE;        // Принудительно включить VRR

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_DISPLAY_SETTINGS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось настроить параметры дисплея: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Параметры дисплея оптимизированы для VRR." << std::endl;
    }
    return result;
}

bool OptimizeGPUMemoryReal()
{
    HANDLE hDevice = OpenDXGKRNLDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    GPU_MEMORY_DATA data;
    data.LeanMemoryLimit = 2147483647;       // Максимальный лимит памяти
    data.TerminationListSizeLimit = 67108864; // Увеличить лимит списка терминации
    data.DisableVaBackedVm = FALSE;          // Не отключать VA-backed VM

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_GPU_MEMORY,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать GPU память: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "GPU память оптимизирована для максимальной производительности." << std::endl;
    }
    return result;
}
