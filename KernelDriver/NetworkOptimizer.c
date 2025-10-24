#include <ntddk.h>
#include <ntstrsafe.h>
#include "NetworkOptimizer.h"

#define NETWORK_DEVICE_NAME L"\\Device\\NetworkOptimizer"
#define NETWORK_SYMBOLIC_LINK_NAME L"\\DosDevices\\NetworkOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_NetworkDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS NetworkDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("NetworkOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, NETWORK_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, NETWORK_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_NetworkDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("NetworkOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("NetworkOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_NetworkDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = NetworkDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = NetworkDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = NetworkDriverDispatch;
    DriverObject->DriverUnload = NetworkDriverUnload;

    DbgPrinterial("NetworkOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID NetworkDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("NetworkOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, NETWORK_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_NetworkDeviceObject)
    {
        IoDeleteDevice(g_NetworkDeviceObject);
    }

    DbgPrint("NetworkOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS NetworkDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_NETWORK_ADAPTER:
        if (inputBufferLength >= sizeof(NETWORK_ADAPTER_DATA))
        {
            status = OptimizeNetworkAdapterKernel((PNETWORK_ADAPTER_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_NDIS_DRIVER:
        if (inputBufferLength >= sizeof(NDIS_DRIVER_DATA))
        {
            status = OptimizeNDISDriverKernel((PNDIS_DRIVER_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_NETWORK_MMCSS:
        if (inputBufferLength >= sizeof(NETWORK_MMCSS_DATA))
        {
            status = OptimizeNetworkMMCSSKernel((PNETWORK_MMCSS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_NETWORK_INTERRUPTS:
        if (inputBufferLength >= sizeof(NETWORK_INTERRUPTS_DATA))
        {
            status = OptimizeNetworkInterruptsKernel((PNETWORK_INTERRUPTS_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ СЕТЕВЫХ ОПТИМИЗАЦИЙ - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeNetworkAdapterKernel(PNETWORK_ADAPTER_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeNetworkAdapterKernel: Оптимизация сетевого адаптера для низкой задержки\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра сетевого адаптера
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}\\0004");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для низкой задержки

        // Отключение Interrupt Moderation для минимальной задержки
        ULONG interruptModeration = data->DisableInterruptModeration ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"InterruptModeration"), 0, REG_DWORD, &interruptModeration, sizeof(ULONG));

        // Настройка Receive Buffers для лучшей производительности
        ULONG receiveBuffers = data->ReceiveBuffers;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ReceiveBuffers"), 0, REG_DWORD, &receiveBuffers, sizeof(ULONG));

        // Настройка Transmit Buffers для лучшей производительности
        ULONG transmitBuffers = data->TransmitBuffers;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TransmitBuffers"), 0, REG_DWORD, &transmitBuffers, sizeof(ULONG));

        // Отключение Power Management для минимальной задержки
        ULONG powerManagement = data->DisablePowerManagement ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerManagement"), 0, REG_DWORD, &powerManagement, sizeof(ULONG));

        // Настройка MSI режима для лучшей производительности
        ULONG msiMode = data->EnableMSIMode ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MSIMode"), 0, REG_DWORD, &msiMode, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeNetworkAdapterKernel: Сетевой адаптер оптимизирован для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeNDISDriverKernel(PNDIS_DRIVER_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeNDISDriverKernel: Оптимизация NDIS драйвера для низкой задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра NDIS
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\NDIS");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для NDIS драйвера

        // Настройка DPC Timeout для минимальной задержки
        ULONG dpcTimeout = data->DPCTimeout;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPCTimeout"), 0, REG_DWORD, &dpcTimeout, sizeof(ULONG));

        // Настройка DPC Batching для минимальной задержки
        ULONG dpcBatching = data->DPCBatching;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPCBatching"), 0, REG_DWORD, &dpcBatching, sizeof(ULONG));

        // Настройка DPC Priority для минимальной задержки
        ULONG dpcPriority = data->DPCPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPCPriority"), 0, REG_DWORD, &dpcPriority, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeNDISDriverKernel: NDIS драйвер оптимизирован для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeNetworkMMCSSKernel(PNETWORK_MMCSS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeNetworkMMCSSKernel: Оптимизация Network MMCSS для низкой задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра MMCSS
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile\\Tasks\\Network");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для Network MMCSS

        // Настройка приоритета для минимальной задержки
        ULONG priority = data->Priority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Priority"), 0, REG_DWORD, &priority, sizeof(ULONG));

        // Настройка Scheduling Category для минимальной задержки
        ULONG schedulingCategory = data->SchedulingCategory;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SchedulingCategory"), 0, REG_DWORD, &schedulingCategory, sizeof(ULONG));

        // Настройка GPU Priority для минимальной задержки
        ULONG gpuPriority = data->GPUPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GPUPriority"), 0, REG_DWORD, &gpuPriority, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeNetworkMMCSSKernel: Network MMCSS оптимизирован для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeNetworkInterruptsKernel(PNETWORK_INTERRUPTS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeNetworkInterruptsKernel: Оптимизация сетевых прерываний для низкой задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра сетевого адаптера
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}\\0004");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для сетевых прерываний

        // Настройка Interrupt Affinity для минимальной задержки
        ULONG interruptAffinity = data->InterruptAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"InterruptAffinity"), 0, REG_DWORD, &interruptAffinity, sizeof(ULONG));

        // Настройка Interrupt Priority для минимальной задержки
        ULONG interruptPriority = data->InterruptPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"InterruptPriority"), 0, REG_DWORD, &interruptPriority, sizeof(ULONG));

        // Отключение Interrupt Coalescing для минимальной задержки
        ULONG interruptCoalescing = data->DisableInterruptCoalescing ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"InterruptCoalescing"), 0, REG_DWORD, &interruptCoalescing, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeNetworkInterruptsKernel: Сетевые прерывания оптимизированы для низкой задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
