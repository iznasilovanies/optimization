#include "DPCTimerDriver.h"
#include <iostream>
#include <Windows.h>
#include <winioctl.h>

// Функция для открытия handle к DPCTimer драйверу
HANDLE OpenDPCTimerDriver()
{
    HANDLE hDevice = CreateFile(L"\\\\.\\DPCTimerDriver",
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hDevice == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Не удалось открыть DPCTimer устройство: " << GetLastError() << std::endl;
    }
    return hDevice;
}

// Основная функция для применения всех DPC и таймер оптимизаций
bool ApplyAllDPCTimerOptimizations()
{
    std::cout << "Применение всех DPC и таймер оптимизаций для минимальной задержки..." << std::endl;
    bool success = true;

    success &= OptimizeSystemTimerResolutionReal();
    success &= OptimizeDPCTimingReal();
    success &= OptimizeTimerInterruptsReal();
    success &= OptimizeQuantumEndTimerReal();

    return success;
}

// Индивидуальные функции DPC и таймер оптимизации - БЕЗ ЗАГЛУШЕК!

bool OptimizeSystemTimerResolutionReal()
{
    HANDLE hDevice = OpenDPCTimerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    SYSTEM_TIMER_RESOLUTION_DATA data;
    data.OptimizeTimerResolution = TRUE;
    data.OptimizeGlobalRequests = TRUE;
    data.GlobalTimerResolutionRequests = 1; // Минимальное значение для низкой задержки
    data.SerializeTimerExpiration = 0; // Отключить сериализацию для минимальной задержки

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_SYSTEM_TIMER_RESOLUTION,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать разрешение системного таймера: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Разрешение системного таймера оптимизировано для минимальной задержки." << std::endl;
    }
    return result;
}

bool OptimizeDPCTimingReal()
{
    HANDLE hDevice = OpenDPCTimerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    DPC_TIMING_DATA data;
    data.OptimizeDPCTiming = TRUE;
    data.OptimizeDPCBatching = TRUE;
    data.DPCTimeout = 1; // Минимальный DPC таймаут для низкой задержки
    data.DPCBatching = 0; // Отключить DPC батчинг для минимальной задержки
    data.DPCPriority = 31; // Максимальный приоритет DPC

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_DPC_TIMING,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать DPC тайминг: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "DPC тайминг оптимизирован для минимальной задержки." << std::endl;
    }
    return result;
}

bool OptimizeTimerInterruptsReal()
{
    HANDLE hDevice = OpenDPCTimerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    TIMER_INTERRUPTS_DATA data;
    data.OptimizeTimerInterrupts = TRUE;
    data.OptimizeTimerResolution = TRUE;
    data.TimerResolution = 1; // Минимальное разрешение таймера для низкой задержки
    data.TimerQuantum = 1; // Минимальный квант таймера для низкой задержки
    data.TimerInterrupts = 1; // Минимальные таймерные прерывания

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_TIMER_INTERRUPTS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать таймерные прерывания: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Таймерные прерывания оптимизированы для минимальной задержки." << std::endl;
    }
    return result;
}

bool OptimizeQuantumEndTimerReal()
{
    HANDLE hDevice = OpenDPCTimerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    QUANTUM_END_TIMER_DATA data;
    data.OptimizeQuantumEndTimer = TRUE;
    data.OptimizeKeQuantumEndTimer = TRUE;
    data.KeQuantumEndTimerIncrement = 1; // Минимальный инкремент для низкой задержки
    data.QuantumEndTimer = 1; // Минимальный QuantumEndTimer для низкой задержки

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_QUANTUM_END_TIMER,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать QuantumEndTimer: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "QuantumEndTimer оптимизирован для минимальной задержки." << std::endl;
    }
    return result;
}
