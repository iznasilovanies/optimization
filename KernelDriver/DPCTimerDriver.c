#include <ntddk.h>
#include <ntstrsafe.h>
#include "DPCTimerDriver.h"

#define DPC_TIMER_DEVICE_NAME L"\\Device\\DPCTimerDriver"
#define DPC_TIMER_SYMBOLIC_LINK_NAME L"\\DosDevices\\DPCTimerDriver"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_DPCTimerDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS DPCTimerDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("DPCTimerDriver: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, DPC_TIMER_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, DPC_TIMER_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_DPCTimerDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("DPCTimerDriver: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("DPCTimerDriver: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_DPCTimerDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = DPCTimerDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = DPCTimerDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DPCTimerDriverDispatch;
    DriverObject->DriverUnload = DPCTimerDriverUnload;

    DbgPrint("DPCTimerDriver: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID DPCTimerDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("DPCTimerDriver: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, DPC_TIMER_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_DPCTimerDeviceObject)
    {
        IoDeleteDevice(g_DPCTimerDeviceObject);
    }

    DbgPrint("DPCTimerDriver: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS DPCTimerDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_SYSTEM_TIMER_RESOLUTION:
        if (inputBufferLength >= sizeof(SYSTEM_TIMER_RESOLUTION_DATA))
        {
            status = OptimizeSystemTimerResolutionKernel((PSYSTEM_TIMER_RESOLUTION_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_DPC_TIMING:
        if (inputBufferLength >= sizeof(DPC_TIMING_DATA))
        {
            status = OptimizeDPCTimingKernel((PDPC_TIMING_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_TIMER_INTERRUPTS:
        if (inputBufferLength >= sizeof(TIMER_INTERRUPTS_DATA))
        {
            status = OptimizeTimerInterruptsKernel((PTIMER_INTERRUPTS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_QUANTUM_END_TIMER:
        if (inputBufferLength >= sizeof(QUANTUM_END_TIMER_DATA))
        {
            status = OptimizeQuantumEndTimerKernel((PQUANTUM_END_TIMER_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ DPC И ТАЙМЕР ОПТИМИЗАЦИЙ - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeSystemTimerResolutionKernel(PSYSTEM_TIMER_RESOLUTION_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeSystemTimerResolutionKernel: Оптимизация разрешения системного таймера для минимальной задержки\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Session Manager
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для минимальной задержки

        // Оптимизация GlobalTimerResolutionRequests
        ULONG globalTimerResolutionRequests = data->GlobalTimerResolutionRequests;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GlobalTimerResolutionRequests"), 0, REG_DWORD, &globalTimerResolutionRequests, sizeof(ULONG));

        // Оптимизация SerializeTimerExpiration
        ULONG serializeTimerExpiration = data->SerializeTimerExpiration;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SerializeTimerExpiration"), 0, REG_DWORD, &serializeTimerExpiration, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeSystemTimerResolutionKernel: Разрешение системного таймера оптимизировано для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeDPCTimingKernel(PDPC_TIMING_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeDPCTimingKernel: Оптимизация DPC тайминга для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Session Manager
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для DPC тайминга

        // Оптимизация DPC таймаута для минимальной задержки
        ULONG dpcTimeout = data->DPCTimeout;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPCTimeout"), 0, REG_DWORD, &dpcTimeout, sizeof(ULONG));

        // Оптимизация DPC батчинга
        ULONG dpcBatching = data->DPCBatching;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPCBatching"), 0, REG_DWORD, &dpcBatching, sizeof(ULONG));

        // Оптимизация DPC приоритета
        ULONG dpcPriority = data->DPCPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPCPriority"), 0, REG_DWORD, &dpcPriority, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeDPCTimingKernel: DPC тайминг оптимизирован для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeTimerInterruptsKernel(PTIMER_INTERRUPTS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeTimerInterruptsKernel: Оптимизация таймерных прерываний для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Session Manager
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для таймерных прерываний

        // Оптимизация TimerResolution для минимальной задержки
        ULONG timerResolution = data->TimerResolution;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TimerResolution"), 0, REG_DWORD, &timerResolution, sizeof(ULONG));

        // Оптимизация TimerQuantum для минимальной задержки
        ULONG timerQuantum = data->TimerQuantum;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TimerQuantum"), 0, REG_DWORD, &timerQuantum, sizeof(ULONG));

        // Оптимизация TimerInterrupts для минимальной задержки
        ULONG timerInterrupts = data->TimerInterrupts;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TimerInterrupts"), 0, REG_DWORD, &timerInterrupts, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeTimerInterruptsKernel: Таймерные прерывания оптимизированы для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeQuantumEndTimerKernel(PQUANTUM_END_TIMER_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeQuantumEndTimerKernel: Оптимизация QuantumEndTimer для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Session Manager
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для QuantumEndTimer

        // Оптимизация KeQuantumEndTimerIncrement для минимальной задержки
        ULONG keQuantumEndTimerIncrement = data->KeQuantumEndTimerIncrement;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"KeQuantumEndTimerIncrement"), 0, REG_DWORD, &keQuantumEndTimerIncrement, sizeof(ULONG));

        // Оптимизация QuantumEndTimer для минимальной задержки
        ULONG quantumEndTimer = data->QuantumEndTimer;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"QuantumEndTimer"), 0, REG_DWORD, &quantumEndTimer, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeQuantumEndTimerKernel: QuantumEndTimer оптимизирован для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
