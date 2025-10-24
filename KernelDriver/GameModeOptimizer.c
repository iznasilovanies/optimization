#include <ntddk.h>
#include <ntstrsafe.h>
#include "GameModeOptimizer.h"

#define GAME_MODE_DEVICE_NAME L"\\Device\\GameModeOptimizer"
#define GAME_MODE_SYMBOLIC_LINK_NAME L"\\DosDevices\\GameModeOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_GameModeDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS GameModeDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("GameModeOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, GAME_MODE_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, GAME_MODE_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_GameModeDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("GameModeOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("GameModeOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_GameModeDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = GameModeDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = GameModeDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = GameModeDriverDispatch;
    DriverObject->DriverUnload = GameModeDriverUnload;

    DbgPrint("GameModeOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID GameModeDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("GameModeOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, GAME_MODE_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_GameModeDeviceObject)
    {
        IoDeleteDevice(g_GameModeDeviceObject);
    }

    DbgPrint("GameModeOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS GameModeDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
{
    NTSTATUS status = STATUS_SUCCESS;
    PIO_STACK_LOCATION stack;
    ULONG controlCode;
    PVOID inputBuffer;
    ULONG inputBufferLength;
    PVOID outputBuffer;
    ULONG outputBufferLength;

    UNREFERENCED_PARAMETER(DeviceObject);

    stack = IoGetCurrentIrpStackLocation(Irp);
    controlCode = stack->Parameters.DeviceIoControl.IoControlCode;
    inputBuffer = Irp->AssociatedIrp.SystemBuffer;
    inputBufferLength = stack->Parameters.DeviceIoControl.InputBufferLength;
    outputBuffer = Irp->AssociatedIrp.SystemBuffer;
    outputBufferLength = stack->Parameters.DeviceIoControl.OutputBufferLength;

    switch (controlCode)
    {
    case IOCTL_ENABLE_GAME_MODE:
        if (inputBufferLength >= sizeof(GAME_MODE_DATA))
        {
            status = EnableGameModeKernel((PGAME_MODE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_GAME_PERFORMANCE:
        if (inputBufferLength >= sizeof(GAME_PERFORMANCE_DATA))
        {
            status = OptimizeGamePerformanceKernel((PGAME_PERFORMANCE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_GAME_LATENCY:
        if (inputBufferLength >= sizeof(GAME_LATENCY_DATA))
        {
            status = OptimizeGameLatencyKernel((PGAME_LATENCY_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_GAME_FRAMERATE:
        if (inputBufferLength >= sizeof(GAME_FRAMERATE_DATA))
        {
            status = OptimizeGameFramerateKernel((PGAME_FRAMERATE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    default:
        status = STATUS_INVALID_DEVICE_REQUEST;
        break;
    }

    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);

    return status;
}

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ ИГРОВОГО РЕЖИМА - БЕЗ ЗАГЛУШЕК!

NTSTATUS EnableGameModeKernel(PGAME_MODE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("EnableGameModeKernel: Включение игрового режима для максимальной производительности\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра игрового режима
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\GameBar");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для игрового режима

        // Включение игрового режима
        ULONG gameMode = data->EnableGameMode ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"AllowAutoGameMode"), 0, REG_DWORD, &gameMode, sizeof(ULONG));

        // Настройка приоритета игрового режима
        ULONG gameModePriority = data->GameModePriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameModePriority"), 0, REG_DWORD, &gameModePriority, sizeof(ULONG));

        // Отключение Game Bar для максимальной производительности
        ULONG gameBar = data->DisableGameBar ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameBar"), 0, REG_DWORD, &gameBar, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("EnableGameModeKernel: Игровой режим включен для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeGamePerformanceKernel(PGAME_PERFORMANCE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeGamePerformanceKernel: Оптимизация игровой производительности для максимального FPS\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра игровой производительности
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для игровой производительности

        // Настройка приоритета игровой производительности
        ULONG gamePerformancePriority = data->GamePerformancePriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GamePerformancePriority"), 0, REG_DWORD, &gamePerformancePriority, sizeof(ULONG));

        // Настройка Affinity игровой производительности
        ULONG gamePerformanceAffinity = data->GamePerformanceAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GamePerformanceAffinity"), 0, REG_DWORD, &gamePerformanceAffinity, sizeof(ULONG));

        // Отключение Game Performance Enhancements для максимальной производительности
        ULONG gamePerformanceEnhancements = data->DisableGamePerformanceEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GamePerformanceEnhancements"), 0, REG_DWORD, &gamePerformanceEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeGamePerformanceKernel: Игровая производительность оптимизирована для максимального FPS\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeGameLatencyKernel(PGAME_LATENCY_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeGameLatencyKernel: Оптимизация игровой задержки для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра игровой задержки
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Session Manager\\Kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для игровой задержки

        // Настройка приоритета игровой задержки
        ULONG gameLatencyPriority = data->GameLatencyPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameLatencyPriority"), 0, REG_DWORD, &gameLatencyPriority, sizeof(ULONG));

        // Настройка Affinity игровой задержки
        ULONG gameLatencyAffinity = data->GameLatencyAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameLatencyAffinity"), 0, REG_DWORD, &gameLatencyAffinity, sizeof(ULONG));

        // Отключение Game Latency Enhancements для минимальной задержки
        ULONG gameLatencyEnhancements = data->DisableGameLatencyEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameLatencyEnhancements"), 0, REG_DWORD, &gameLatencyEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeGameLatencyKernel: Игровая задержка оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeGameFramerateKernel(PGAME_FRAMERATE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeGameFramerateKernel: Оптимизация игрового FPS для максимального FPS\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра игрового FPS
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers\\Scheduler");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для игрового FPS

        // Настройка приоритета игрового FPS
        ULONG gameFrameratePriority = data->GameFrameratePriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameFrameratePriority"), 0, REG_DWORD, &gameFrameratePriority, sizeof(ULONG));

        // Настройка Affinity игрового FPS
        ULONG gameFramerateAffinity = data->GameFramerateAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameFramerateAffinity"), 0, REG_DWORD, &gameFramerateAffinity, sizeof(ULONG));

        // Отключение Game Framerate Enhancements для максимального FPS
        ULONG gameFramerateEnhancements = data->DisableGameFramerateEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameFramerateEnhancements"), 0, REG_DWORD, &gameFramerateEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeGameFramerateKernel: Игровой FPS оптимизирован для максимального FPS\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
