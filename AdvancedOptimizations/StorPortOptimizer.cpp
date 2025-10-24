#include "StorPortOptimizer.h"
#include <iostream>
#include <Windows.h>
#include <winioctl.h>

// Функция для открытия handle к StorPort драйверу
HANDLE OpenStorPortDriver()
{
    HANDLE hDevice = CreateFile(L"\\\\.\\StorPortOptimizer",
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hDevice == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Не удалось открыть StorPort устройство: " << GetLastError() << std::endl;
    }
    return hDevice;
}

// Основная функция для применения всех StorPort оптимизаций
bool ApplyAllStorPortOptimizations()
{
    std::cout << "Применение всех StorPort оптимизаций для низкой задержки..." << std::endl;
    bool success = true;

    success &= OptimizeStorPortGlobalReal();
    success &= OptimizeStorNVMeParametersReal();
    success &= OptimizeNVMeDeviceParametersReal();
    success &= OptimizeDiskParametersReal();

    return success;
}

// Индивидуальные функции StorPort оптимизации - БЕЗ ЗАГЛУШЕК!

bool OptimizeStorPortGlobalReal()
{
    HANDLE hDevice = OpenStorPortDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    STORPORT_GLOBAL_DATA data;
    data.OptimizeDPCCompletion = TRUE;
    data.DisableTelemetry = TRUE;
    data.OptimizeHMB = TRUE;
    data.DpcCompletionLimit = 128;

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_STORPORT_GLOBAL,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать глобальные параметры StorPort: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Глобальные параметры StorPort оптимизированы для низкой задержки." << std::endl;
    }
    return result;
}

bool OptimizeStorNVMeParametersReal()
{
    HANDLE hDevice = OpenStorPortDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    STORNVME_PARAMETERS_DATA data;
    data.OptimizeBusyTiming = TRUE;
    data.OptimizeTimeouts = TRUE;
    data.BusyPauseTimeInMs = 1;
    data.IoTimeoutValue = 30000;
    data.IoLatencyCap = 1000;

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_STORNVME_PARAMETERS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать параметры STORNVME: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Параметры STORNVME оптимизированы для низкой задержки." << std::endl;
    }
    return result;
}

bool OptimizeNVMeDeviceParametersReal()
{
    HANDLE hDevice = OpenStorPortDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    NVME_DEVICE_PARAMETERS_DATA data;
    data.OptimizeQueueDepth = TRUE;
    data.DisableInterruptCoalescing = TRUE;
    data.DisablePolling = TRUE;
    data.IoQueueDepth = 64;
    data.IoSubmissionQueueCount = 8;
    data.IoCompletionQueueCount = 8;
    data.MaxTransferSize = 0x100000;
    data.HostMemoryBufferBytes = 0x4000000;

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_NVME_DEVICE_PARAMETERS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать параметры NVMe устройства: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Параметры NVMe устройства оптимизированы для низкой задержки." << std::endl;
    }
    return result;
}

bool OptimizeDiskParametersReal()
{
    HANDLE hDevice = OpenStorPortDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    DISK_PARAMETERS_DATA data;
    data.OptimizeBusyTiming = TRUE;
    data.DisableIdlePowerManagement = TRUE;
    data.DisableLogoETW = TRUE;
    data.BusyPauseTime = 1;
    data.BusyRetryCount = 3;
    data.MinimumIdleTimeoutInMS = 0;

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_DISK_PARAMETERS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать параметры диска: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Параметры диска оптимизированы для низкой задержки." << std::endl;
    }
    return result;
}
