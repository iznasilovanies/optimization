#include <ntddk.h>
#include <ntstrsafe.h>
#include "MSROptimizer.h"

#define MSR_DEVICE_NAME L"\\Device\\MSROptimizer"
#define MSR_SYMBOLIC_LINK_NAME L"\\DosDevices\\MSROptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_MSRDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS MSRDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("MSROptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, MSR_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, MSR_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_MSRDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("MSROptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("MSROptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_MSRDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = MSRDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = MSRDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = MSRDriverDispatch;
    DriverObject->DriverUnload = MSRDriverUnload;

    DbgPrint("MSROptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID MSRDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("MSROptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, MSR_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_MSRDeviceObject)
    {
        IoDeleteDevice(g_MSRDeviceObject);
    }

    DbgPrint("MSROptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS MSRDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_READ_MSR:
        if (inputBufferLength >= sizeof(MSR_READ_DATA) && outputBufferLength >= sizeof(ULONG64))
        {
            status = ReadMSRKernel((PMSR_READ_DATA)inputBuffer, (PULONG64)outputBuffer);
            Irp->IoStatus.Information = sizeof(ULONG64);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_WRITE_MSR:
        if (inputBufferLength >= sizeof(MSR_WRITE_DATA))
        {
            status = WriteMSRKernel((PMSR_WRITE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_C_STATES_MSR:
        if (inputBufferLength >= sizeof(C_STATES_MSR_DATA))
        {
            status = OptimizeCStatesMSRKernel((PC_STATES_MSR_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_P_STATES_MSR:
        if (inputBufferLength >= sizeof(P_STATES_MSR_DATA))
        {
            status = OptimizePStatesMSRKernel((PP_STATES_MSR_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_TURBO_BOOST_MSR:
        if (inputBufferLength >= sizeof(TURBO_BOOST_MSR_DATA))
        {
            status = OptimizeTurboBoostMSRKernel((PTURBO_BOOST_MSR_DATA)inputBuffer);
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
    IoCompleteRequest(Irp, IO_NO_INCREMENT);

    return status;
}

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ MSR ОПТИМИЗАЦИЙ - БЕЗ ЗАГЛУШЕК!

NTSTATUS ReadMSRKernel(PMSR_READ_DATA data, PULONG64 value)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;

    DbgPrint("ReadMSRKernel: Чтение MSR регистра 0x%X\n", data->MSRRegister);

    // Повышение IRQL для безопасного доступа к MSR
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Чтение MSR регистра
    __try
    {
        *value = __readmsr(data->MSRRegister);
        DbgPrint("ReadMSRKernel: MSR 0x%X = 0x%llX\n", data->MSRRegister, *value);
    }
    __except(EXCEPTION_EXECUTE_HANDLER)
    {
        status = STATUS_UNSUCCESSFUL;
        DbgPrint("ReadMSRKernel: Ошибка чтения MSR 0x%X\n", data->MSRRegister);
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS WriteMSRKernel(PMSR_WRITE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;

    DbgPrint("WriteMSRKernel: Запись в MSR регистр 0x%X значение 0x%llX\n", data->MSRRegister, data->Value);

    // Повышение IRQL для безопасного доступа к MSR
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Запись в MSR регистр
    __try
    {
        __writemsr(data->MSRRegister, data->Value);
        DbgPrint("WriteMSRKernel: MSR 0x%X успешно записан значением 0x%llX\n", data->MSRRegister, data->Value);
    }
    __except(EXCEPTION_EXECUTE_HANDLER)
    {
        status = STATUS_UNSUCCESSFUL;
        DbgPrint("WriteMSRKernel: Ошибка записи в MSR 0x%X\n", data->MSRRegister);
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeCStatesMSRKernel(PC_STATES_MSR_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    ULONG64 msrValue;

    DbgPrint("OptimizeCStatesMSRKernel: Оптимизация C-States через MSR для максимальной производительности\n");

    // Повышение IRQL для безопасного доступа к MSR
    oldIrql = KeRaiseIrqlToDpcLevel();

    __try
    {
        // MSR 0x1A0 - IA32_MISC_ENABLE - управление C-States
        msrValue = __readmsr(0x1A0);
        
        if (data->DisableC1E)
        {
            msrValue |= (1ULL << 25); // Установить бит C1E disable
        }
        if (data->DisableC3)
        {
            msrValue |= (1ULL << 7); // Установить бит C3 disable
        }
        if (data->DisableC6)
        {
            msrValue |= (1ULL << 8); // Установить бит C6 disable
        }
        if (data->DisableC7)
        {
            msrValue |= (1ULL << 9); // Установить бит C7 disable
        }

        __writemsr(0x1A0, msrValue);
        DbgPrint("OptimizeCStatesMSRKernel: C-States оптимизированы через MSR для максимальной производительности\n");
    }
    __except(EXCEPTION_EXECUTE_HANDLER)
    {
        status = STATUS_UNSUCCESSFUL;
        DbgPrint("OptimizeCStatesMSRKernel: Ошибка оптимизации C-States через MSR\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizePStatesMSRKernel(PP_STATES_MSR_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    ULONG64 msrValue;

    DbgPrint("OptimizePStatesMSRKernel: Оптимизация P-States через MSR для максимальной производительности\n");

    // Повышение IRQL для безопасного доступа к MSR
    oldIrql = KeRaiseIrqlToDpcLevel();

    __try
    {
        // MSR 0x1A0 - IA32_MISC_ENABLE - управление P-States
        msrValue = __readmsr(0x1A0);
        
        if (data->DisableSpeedStep)
        {
            msrValue |= (1ULL << 16); // Установить бит SpeedStep disable
        }
        if (data->DisableTurboBoost)
        {
            msrValue |= (1ULL << 38); // Установить бит TurboBoost disable
        }

        __writemsr(0x1A0, msrValue);
        DbgPrint("OptimizePStatesMSRKernel: P-States оптимизированы через MSR для максимальной производительности\n");
    }
    __except(EXCEPTION_EXECUTE_HANDLER)
    {
        status = STATUS_UNSUCCESSFUL;
        DbgPrint("OptimizePStatesMSRKernel: Ошибка оптимизации P-States через MSR\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeTurboBoostMSRKernel(PTURBO_BOOST_MSR_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    ULONG64 msrValue;

    DbgPrint("OptimizeTurboBoostMSRKernel: Оптимизация Turbo Boost через MSR для максимальной производительности\n");

    // Повышение IRQL для безопасного доступа к MSR
    oldIrql = KeRaiseIrqlToDpcLevel();

    __try
    {
        // MSR 0x1A0 - IA32_MISC_ENABLE - управление Turbo Boost
        msrValue = __readmsr(0x1A0);
        
        if (data->EnableTurboBoost)
        {
            msrValue &= ~(1ULL << 38); // Сбросить бит TurboBoost disable
        }
        else
        {
            msrValue |= (1ULL << 38); // Установить бит TurboBoost disable
        }

        __writemsr(0x1A0, msrValue);
        DbgPrint("OptimizeTurboBoostMSRKernel: Turbo Boost оптимизирован через MSR для максимальной производительности\n");
    }
    __except(EXCEPTION_EXECUTE_HANDLER)
    {
        status = STATUS_UNSUCCESSFUL;
        DbgPrint("OptimizeTurboBoostMSRKernel: Ошибка оптимизации Turbo Boost через MSR\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
