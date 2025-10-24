#include "RealSystemOptimizer.h"
#include <iostream>
#include <Windows.h>
#include <string>
#include <vector>
#include <winioctl.h>

// Функция для открытия handle к кернел драйверу
HANDLE OpenRealKernelDriver()
{
    HANDLE hDevice = CreateFile(L"\\\\.\\RealKernelOptimizer",
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hDevice == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Не удалось открыть устройство: " << GetLastError() << std::endl;
    }
    return hDevice;
}

// Основная функция для применения всех реальных оптимизаций
bool ApplyAllRealOptimizations()
{
    std::cout << "Применение всех РЕАЛЬНЫХ кернел оптимизаций..." << std::endl;
    bool success = true;

    success &= OptimizeWin32PrioritySeparationReal();
    success &= OptimizeMMCSSReal();
    success &= OptimizeHAGSReal();
    success &= OptimizeFSOReal();
    success &= OptimizeUSBControllersReal();
    success &= OptimizeTimersReal();
    success &= OptimizeSystemTimerInterruptsReal();
    success &= OptimizeDWMAndCSRSSReal();
    success &= OptimizeGameInputServicesReal();
    success &= OptimizeCStatesReal();
    success &= OptimizeInterruptAffinityReal();
    success &= OptimizeDPCAffinityReal();
    success &= OptimizeMSRRegistersReal();

    return success;
}

// Индивидуальные функции реальных оптимизаций - БЕЗ ЗАГЛУШЕК!

bool OptimizeWin32PrioritySeparationReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    WIN32_PRIORITY_SEPARATION_DATA data;
    data.Value = 0x24; // Оптимальное значение для игр

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_WIN32_PRIORITY_SEPARATION,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось установить Win32PrioritySeparation: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Win32PrioritySeparation установлен в 0x24." << std::endl;
    }
    return result;
}

bool OptimizeMMCSSReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    MMCSS_OPTIMIZATION_DATA data;
    data.AffinityMask = 0xFF; // Использовать все ядра
    data.Priority = 3;        // Высокий приоритет
    data.QoSLevel = 3;        // Высокий QoS

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_MMCSS_ADVANCED,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать MMCSS: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "MMCSS оптимизирован для игр." << std::endl;
    }
    return result;
}

bool OptimizeHAGSReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    HAGS_OPTIMIZATION_DATA data;
    data.Enabled = TRUE;  // Включить HAGS
    data.Mode = 2;        // Режим HAGS

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_HAGS_ADVANCED,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать HAGS: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "HAGS включен для низкой задержки." << std::endl;
    }
    return result;
}

bool OptimizeFSOReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    FSO_OPTIMIZATION_DATA data;
    data.Enabled = TRUE;  // Включить FSO
    data.Mode = 0;        // Режим FSO

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_FSO_ADVANCED,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать FSO: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Fullscreen Optimizations включены." << std::endl;
    }
    return result;
}

bool OptimizeUSBControllersReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    USB_OPTIMIZATION_DATA data;
    data.IMODEnabled = FALSE; // Отключить Interrupt Moderation для низкой задержки
    data.MSIEnabled = TRUE;   // Включить MSI режим
    data.ControllerId = 0;    // Первый контроллер

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_USB_ADVANCED,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать USB контроллеры: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "USB контроллеры оптимизированы для низкой задержки." << std::endl;
    }
    return result;
}

bool OptimizeTimersReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    TIMER_OPTIMIZATION_DATA data;
    data.TimerResolution = 1000;    // 1ms разрешение таймера
    data.HighPrecision = TRUE;      // Высокая точность

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_TIMERS_ADVANCED,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать таймеры: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Таймеры оптимизированы для высокой точности." << std::endl;
    }
    return result;
}

bool OptimizeSystemTimerInterruptsReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    SYSTEM_TIMER_DATA data;
    data.HighFrequencyMode = TRUE;     // Высокочастотный режим
    data.InterruptFrequency = 10000;   // 10kHz частота прерываний

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_SYSTEM_TIMER_INTERRUPTS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать системные прерывания таймера: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Системные прерывания таймера оптимизированы." << std::endl;
    }
    return result;
}

bool OptimizeDWMAndCSRSSReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    DWM_CSRSS_DATA data;
    data.OptimizeDWM = TRUE;       // Оптимизировать DWM
    data.OptimizeCSRSS = TRUE;     // Оптимизировать CSRSS
    data.AffinityMask = 0xFF;      // Использовать все ядра

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_DWM_CSRSS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать DWM и CSRSS: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "DWM и CSRSS потоки оптимизированы." << std::endl;
    }
    return result;
}

bool OptimizeGameInputServicesReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    GAME_INPUT_DATA data;
    data.DisableGameInputService = TRUE;  // Отключить GameInput сервис
    data.OptimizeInputThreads = TRUE;     // Оптимизировать потоки ввода

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_GAME_INPUT_SERVICES,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать игровые сервисы ввода: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Игровые сервисы ввода оптимизированы." << std::endl;
    }
    return result;
}

bool OptimizeCStatesReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    C_STATES_DATA data;
    data.DisableCStates = TRUE;    // Отключить C-States для максимальной производительности
    data.MaxCState = 0;           // Максимальный C-State = 0 (C0)

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_C_STATES_ADVANCED,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать C-States: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "C-States отключены для максимальной производительности." << std::endl;
    }
    return result;
}

bool OptimizeInterruptAffinityReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    INTERRUPT_AFFINITY_DATA data;
    data.AffinityMask = 0xFF;     // Использовать все ядра для прерываний
    data.DeviceType = 0;          // Все устройства

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_INTERRUPT_AFFINITY,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать аффинити прерываний: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Аффинити прерываний оптимизировано." << std::endl;
    }
    return result;
}

bool OptimizeDPCAffinityReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    DPC_AFFINITY_DATA data;
    data.AffinityMask = 0xFF;     // Использовать все ядра для DPC
    data.Priority = 2;            // Высокий приоритет DPC

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_DPC_AFFINITY,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать аффинити DPC: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Аффинити DPC оптимизировано." << std::endl;
    }
    return result;
}

bool OptimizeMSRRegistersReal()
{
    HANDLE hDevice = OpenRealKernelDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    MSR_REGISTERS_DATA data;
    data.OptimizePowerManagement = TRUE;   // Оптимизировать управление питанием
    data.OptimizePerformance = TRUE;       // Оптимизировать производительность
    data.MSRAddress = 0;                   // Будет установлен драйвером
    data.MSRValue = 0;                     // Будет установлен драйвером

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_MSR_REGISTERS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать MSR регистры: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "MSR регистры оптимизированы для производительности." << std::endl;
    }
    return result;
}