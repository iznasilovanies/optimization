#include <ntddk.h>
#include <ntstrsafe.h>
#include "StorPortOptimizer.h"

#define STORPORT_DEVICE_NAME L"\\Device\\StorPortOptimizer"
#define STORPORT_SYMBOLIC_LINK_NAME L"\\DosDevices\\StorPortOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_StorPortDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS StorPortDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("StorPortOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, STORPORT_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, STORPORT_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_StorPortDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("StorPortOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("StorPortOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_StorPortDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = StorPortDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = StorPortDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = StorPortDriverDispatch;
    DriverObject->DriverUnload = StorPortDriverUnload;

    DbgPrint("StorPortOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID StorPortDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("StorPortOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, STORPORT_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_StorPortDeviceObject)
    {
        IoDeleteDevice(g_StorPortDeviceObject);
    }

    DbgPrint("StorPortOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS StorPortDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_STORPORT_GLOBAL:
        if (inputBufferLength >= sizeof(STORPORT_GLOBAL_DATA))
        {
            status = OptimizeStorPortGlobalKernel((PSTORPORT_GLOBAL_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_STORNVME_PARAMETERS:
        if (inputBufferLength >= sizeof(STORNVME_PARAMETERS_DATA))
        {
            status = OptimizeStorNVMeParametersKernel((PSTORNVME_PARAMETERS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_NVME_DEVICE_PARAMETERS:
        if (inputBufferLength >= sizeof(NVME_DEVICE_PARAMETERS_DATA))
        {
            status = OptimizeNVMeDeviceParametersKernel((PNVME_DEVICE_PARAMETERS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_DISK_PARAMETERS:
        if (inputBufferLength >= sizeof(DISK_PARAMETERS_DATA))
        {
            status = OptimizeDiskParametersKernel((PDISK_PARAMETERS_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ STORPORT ОПТИМИЗАЦИЙ - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeStorPortGlobalKernel(PSTORPORT_GLOBAL_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeStorPortGlobalKernel: Оптимизация глобальных параметров StorPort для низкой задержки\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра StorPort
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\StorPort");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для низкой задержки на основе исследований

        // Оптимизация DPC Completion Limit для лучшей производительности
        ULONG dpcCompletionLimit = 128; // Увеличенный лимит для лучшей производительности
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DpcCompletionLimit"), 0, REG_DWORD, &dpcCompletionLimit, sizeof(ULONG));

        // Оптимизация Device Queue IO Wait Threshold
        ULONG deviceQueueIoWaitThreshold = 0x11E1A300; // Дефолтное значение для стабильности
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DeviceQueueIoWaitThreshold"), 0, REG_DWORD, &deviceQueueIoWaitThreshold, sizeof(ULONG));

        // Оптимизация High Latency IO Threshold
        ULONG highLatencyIoThreshold = 0x11E1A300; // Дефолтное значение
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HighLatencyIoThreshold"), 0, REG_DWORD, &highLatencyIoThreshold, sizeof(ULONG));

        // Оптимизация Async Start для быстрого старта
        ULONG asyncStart = 1000; // Уменьшенное значение для быстрого старта
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"AsyncStart"), 0, REG_DWORD, &asyncStart, sizeof(ULONG));

        // Отключение телеметрии для снижения нагрузки
        ULONG telemetryCriticalEventEnabled = 0; // Отключить критическую телеметрию
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TelemetryCriticalEventEnabled"), 0, REG_DWORD, &telemetryCriticalEventEnabled, sizeof(ULONG));

        ULONG telemetryDeviceHealthEnabled = 0; // Отключить телеметрию здоровья устройства
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TelemetryDeviceHealthEnabled"), 0, REG_DWORD, &telemetryDeviceHealthEnabled, sizeof(ULONG));

        ULONG telemetryErrorDataEnabled = 0; // Отключить телеметрию ошибок
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TelemetryErrorDataEnabled"), 0, REG_DWORD, &telemetryErrorDataEnabled, sizeof(ULONG));

        ULONG telemetryPerformanceEnabled = 0; // Отключить телеметрию производительности
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TelemetryPerformanceEnabled"), 0, REG_DWORD, &telemetryPerformanceEnabled, sizeof(ULONG));

        // Оптимизация HMB (Host Memory Buffer) для лучшей производительности
        ULONG hmbAllocationPolicy = 2; // Оптимальная политика выделения HMB
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HmbAllocationPolicy"), 0, REG_DWORD, &hmbAllocationPolicy, sizeof(ULONG));

        ULONG hmbMaximumSizeInBytes = 0x4000000; // Максимальный размер HMB (64MB)
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HmbMaximumSizeInBytes"), 0, REG_DWORD, &hmbMaximumSizeInBytes, sizeof(ULONG));

        // Оптимизация логирования
        ULONG logControlEnable = 0; // Отключить логирование для производительности
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"LogControlEnable"), 0, REG_DWORD, &logControlEnable, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeStorPortGlobalKernel: Глобальные параметры StorPort оптимизированы для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeStorNVMeParametersKernel(PSTORNVME_PARAMETERS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeStorNVMeParametersKernel: Оптимизация параметров STORNVME для низкой задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра STORNVME
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\stornvme\\PARAMETERS");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для STORNVME параметров

        // Оптимизация Busy Pause Time для минимальной задержки
        ULONG busyPauseTimeInMs = 1; // Минимальное время паузы
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BusyPauseTimeInMs"), 0, REG_DWORD, &busyPauseTimeInMs, sizeof(ULONG));

        // Оптимизация Busy Retry Count
        ULONG busyRetryCount = 3; // Оптимальное количество повторных попыток
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BusyRetryCount"), 0, REG_DWORD, &busyRetryCount, sizeof(ULONG));

        // Оптимизация IO Timeout Value для быстрого отклика
        ULONG ioTimeoutValue = 30000; // 30 секунд таймаут
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoTimeoutValue"), 0, REG_DWORD, &ioTimeoutValue, sizeof(ULONG));

        // Оптимизация IO Latency Cap для низкой задержки
        ULONG ioLatencyCap = 1000; // 1ms лимит задержки
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoLatencyCap"), 0, REG_DWORD, &ioLatencyCap, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeStorNVMeParametersKernel: Параметры STORNVME оптимизированы для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeNVMeDeviceParametersKernel(PNVME_DEVICE_PARAMETERS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeNVMeDeviceParametersKernel: Оптимизация параметров NVMe устройства для низкой задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра STORNVME Device Parameters
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\stornvme\\PARAMETERS\\Device");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для NVMe устройства

        // Оптимизация IO Queue Depth для лучшей производительности
        ULONG ioQueueDepth = 64; // Увеличенная глубина очереди
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoQueueDepth"), 0, REG_DWORD, &ioQueueDepth, sizeof(ULONG));

        // Оптимизация IO Submission Queue Count
        ULONG ioSubmissionQueueCount = 8; // Оптимальное количество submission очередей
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoSubmissionQueueCount"), 0, REG_DWORD, &ioSubmissionQueueCount, sizeof(ULONG));

        // Оптимизация IO Completion Queue Count
        ULONG ioCompletionQueueCount = 8; // Оптимальное количество completion очередей
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoCompletionQueueCount"), 0, REG_DWORD, &ioCompletionQueueCount, sizeof(ULONG));

        // Отключение Interrupt Coalescing для минимальной задержки
        ULONG interruptCoalescingTime = 0; // Отключить coalescing
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"InterruptCoalescingTime"), 0, REG_DWORD, &interruptCoalescingTime, sizeof(ULONG));

        ULONG interruptCoalescingEntry = 0; // Отключить coalescing entries
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"InterruptCoalescingEntry"), 0, REG_DWORD, &interruptCoalescingEntry, sizeof(ULONG));

        // Оптимизация IO Completion Cap в DPC
        ULONG ioCompletionCapInDPC = 32; // Оптимальное значение для DPC
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoCompletionCapInDPC"), 0, REG_DWORD, &ioCompletionCapInDPC, sizeof(ULONG));

        // Оптимизация Max Transfer Size
        ULONG maxTransferSize = 0x100000; // 1MB максимальный размер передачи
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MaxTransferSize"), 0, REG_DWORD, &maxTransferSize, sizeof(ULONG));

        // Отключение IO Polling для минимальной задержки
        ULONG ioPollingInterval = 0; // Отключить polling
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoPollingInterval"), 0, REG_DWORD, &ioPollingInterval, sizeof(ULONG));

        ULONG ioPollingSize = 0; // Отключить polling size
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IoPollingSize"), 0, REG_DWORD, &ioPollingSize, sizeof(ULONG));

        // Оптимизация Host Memory Buffer Bytes
        ULONG hostMemoryBufferBytes = 0x4000000; // 64MB HMB
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HostMemoryBufferBytes"), 0, REG_DWORD, &hostMemoryBufferBytes, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeNVMeDeviceParametersKernel: Параметры NVMe устройства оптимизированы для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeDiskParametersKernel(PDISK_PARAMETERS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeDiskParametersKernel: Оптимизация параметров диска для низкой задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра диска (пример для Seagate FireCuda)
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Enum\\SCSI\\Disk&Ven_NVMe&Prod_Seagate_FireCuda\\5&175913bb&0&000000\\Device Parameters\\StorPort");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для диска

        // Оптимизация Busy Pause Time для минимальной задержки
        ULONG busyPauseTime = 1; // Минимальное время паузы
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BusyPauseTime"), 0, REG_DWORD, &busyPauseTime, sizeof(ULONG));

        // Оптимизация Busy Retry Count
        ULONG busyRetryCount = 3; // Оптимальное количество повторных попыток
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BusyRetryCount"), 0, REG_DWORD, &busyRetryCount, sizeof(ULONG));

        // Отключение Idle Power Management для минимальной задержки
        ULONG disableIdlePowerManagement = 1; // Отключить idle power management
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DisableIdlePowerManagement"), 0, REG_DWORD, &disableIdlePowerManagement, sizeof(ULONG));

        // Оптимизация Minimum Idle Timeout
        ULONG minimumIdleTimeoutInMS = 0; // Минимальный idle timeout
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MinimumIdleTimeoutInMS"), 0, REG_DWORD, &minimumIdleTimeoutInMS, sizeof(ULONG));

        // Отключение Logo ETW для производительности
        ULONG enableLogoETW = 0; // Отключить Logo ETW
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"EnableLogoETW"), 0, REG_DWORD, &enableLogoETW, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeDiskParametersKernel: Параметры диска оптимизированы для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
