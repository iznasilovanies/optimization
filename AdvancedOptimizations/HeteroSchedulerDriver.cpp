#include "HeteroSchedulerDriver.h"
#include <iostream>
#include <Windows.h>
#include <winioctl.h>

// Функция для открытия handle к HeteroScheduler драйверу
HANDLE OpenHeteroSchedulerDriver()
{
    HANDLE hDevice = CreateFile(L"\\\\.\\HeteroSchedulerDriver",
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hDevice == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Не удалось открыть HeterosScheduler устройство: " << GetLastError() << std::endl;
    }
    return hDevice;
}

// Основная функция для применения всех гетерогенных оптимизаций
bool ApplyAllHeteroSchedulerOptimizations()
{
    std::cout << "Применение всех гетерогенных оптимизаций планирования..." << std::endl;
    bool success = true;

    // Настройка SmallProcessorMask для AMD Ryzen (например, ядра 0-3 как маленькие)
    success &= SetSmallProcessorMaskReal(0, 0xF); // Первые 4 ядра как маленькие

    success &= SetHeteroPolicyReal();
    success &= SetDynamicHeteroParametersReal();
    success &= OptimizeHeteroSchedulingReal();
    success &= SetFavoredCorePolicyReal();
    success &= OptimizeCCDPolicyReal();

    return success;
}

// Индивидуальные функции гетерогенного планирования - БЕЗ ЗАГЛУШЕК!

bool SetSmallProcessorMaskReal(ULONG groupId, ULONG smallProcessorMask)
{
    HANDLE hDevice = OpenHeteroSchedulerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    SMALL_PROCESSOR_MASK_DATA data;
    data.GroupId = groupId;
    data.SmallProcessorMask = smallProcessorMask;

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_SMALL_PROCESSOR_MASK,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось установить SmallProcessorMask: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "SmallProcessorMask установлен: группа " << groupId << ", маска 0x" << std::hex << smallProcessorMask << std::dec << std::endl;
    }
    return result;
}

bool SetHeteroPolicyReal()
{
    HANDLE hDevice = OpenHeteroSchedulerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    HETERO_POLICY_DATA data;
    data.BootHeteroPolicyOverride = 0;           // Не переопределять политику при загрузке
    data.HeteroMultiCoreClassesEnabled = 0xFFFFFFFF;  // Включить все классы ядер
    data.HeteroMultiClassParkingEnabled = 0xFFFFFFFF; // Включить парковку для всех классов

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_HETERO_POLICY,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось установить гетерогенную политику: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Гетерогенная политика установлена." << std::endl;
    }
    return result;
}

bool SetDynamicHeteroParametersReal()
{
    HANDLE hDevice = OpenHeteroSchedulerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    DYNAMIC_HETERO_DATA data;
    data.DefaultDynamicHeteroCpuPolicy = 3;              // Small (3) - использовать маленькие ядра по умолчанию
    data.DynamicHeteroCpuPolicyMask = 7;                 // Все факторы важности
    data.DynamicHeteroCpuPolicyImportant = 2;            // LargeOrIdle (2) - для важных задач
    data.DynamicHeteroCpuPolicyImportantShort = 3;       // Small (3) - для коротких важных задач
    data.DynamicHeteroCpuPolicyImportantPriority = 8;    // Приоритет для определения важности
    data.DynamicHeteroCpuPolicyExpectedRuntime = 5200;   // 5.2 секунды в миллисекундах

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_DYNAMIC_HETERO_PARAMETERS,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось установить динамические параметры: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Динамические параметры гетерогенного планирования установлены." << std::endl;
    }
    return result;
}

bool OptimizeHeteroSchedulingReal()
{
    HANDLE hDevice = OpenHeteroSchedulerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    HETERO_SCHEDULING_DATA data;
    data.HeteroSchedulerOptions = 0;         // Опции планировщика
    data.HeteroSchedulerOptionsMask = 0;     // Маска опций
    data.CacheAwareScheduling = 0x2F;        // Кэш-осведомленное планирование

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_HETERO_SCHEDULING,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать гетерогенное планирование: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Гетерогенное планирование оптимизировано." << std::endl;
    }
    return result;
}

bool SetFavoredCorePolicyReal()
{
    HANDLE hDevice = OpenHeteroSchedulerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    FAVORED_CORE_DATA data;
    data.HeteroFavoredCoreFallback = 0;          // Не использовать fallback для предпочитаемых ядер
    data.VirtualHeteroHysteresis = 0xFFFFFFFF;   // Максимальная гистерезис

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_SET_FAVORED_CORE_POLICY,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось установить политику предпочитаемых ядер: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "Политика предпочитаемых ядер установлена." << std::endl;
    }
    return result;
}

bool OptimizeCCDPolicyReal()
{
    HANDLE hDevice = OpenHeteroSchedulerDriver();
    if (hDevice == INVALID_HANDLE_VALUE) return false;

    CCD_POLICY_DATA data;
    data.RebalanceMinPriority = 1;           // Минимальный приоритет для ребалансировки
    data.IdealNodeRandomized = 1;            // Случайный выбор идеального узла
    data.ForceParkingRequested = 1;          // Принудительная парковка ядер

    DWORD bytesReturned;
    BOOL result = DeviceIoControl(hDevice,
        IOCTL_OPTIMIZE_CCD_POLICY,
        &data, sizeof(data),
        NULL, 0,
        &bytesReturned, NULL);

    CloseHandle(hDevice);
    if (!result)
    {
        std::cerr << "Не удалось оптимизировать CCD политику: " << GetLastError() << std::endl;
    }
    else
    {
        std::cout << "CCD политика оптимизирована для AMD Ryzen." << std::endl;
    }
    return result;
}
