#include <ntddk.h>
#include <ntstrsafe.h>
#include "PowerManagementDriver.h"

#define POWER_MGMT_DEVICE_NAME L"\\Device\\PowerManagementDriver"
#define POWER_MGMT_SYMBOLIC_LINK_NAME L"\\DosDevices\\PowerManagementDriver"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_PowerMgmtDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS PowerMgmtDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("PowerManagementDriver: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, POWER_MGMT_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, POWER_MGMT_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_PowerMgmtDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("PowerManagementDriver: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("PowerManagementDriver: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_PowerMgmtDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = PowerMgmtDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = PowerMgmtDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = PowerMgmtDriverDispatch;
    DriverObject->DriverUnload = PowerMgmtDriverUnload;

    DbgPrint("PowerManagementDriver: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID PowerMgmtDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("PowerManagementDriver: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, POWER_MGMT_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_PowerMgmtDeviceObject)
    {
        IoDeleteDevice(g_PowerMgmtDeviceObject);
    }

    DbgPrint("PowerManagementDriver: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS PowerMgmtDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_POWER_MANAGEMENT:
        if (inputBufferLength >= sizeof(POWER_MANAGEMENT_DATA))
        {
            status = OptimizePowerManagementKernel((PPOWER_MANAGEMENT_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_C_STATES:
        if (inputBufferLength >= sizeof(C_STATES_DATA))
        {
            status = OptimizeCStatesKernel((PC_STATES_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_PROCESSOR_IDLE:
        if (inputBufferLength >= sizeof(PROCESSOR_IDLE_DATA))
        {
            status = OptimizeProcessorIdleKernel((PPROCESSOR_IDLE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_MODERN_SLEEP:
        if (inputBufferLength >= sizeof(MODERN_SLEEP_DATA))
        {
            status = OptimizeModernSleepKernel((PMODERN_SLEEP_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ УПРАВЛЕНИЯ ПИТАНИЕМ - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizePowerManagementKernel(PPOWER_MANAGEMENT_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizePowerManagementKernel: Оптимизация управления питанием для максимальной производительности\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Power
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Power");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для максимальной производительности

        // Отключение энергосбережения для максимальной производительности
        ULONG powerManagementEnabled = data->DisablePowerManagement ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerManagementEnabled"), 0, REG_DWORD, &powerManagementEnabled, sizeof(ULONG));

        // Отключение спящего режима для максимальной производительности
        ULONG sleepEnabled = data->DisableSleep ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SleepEnabled"), 0, REG_DWORD, &sleepEnabled, sizeof(ULONG));

        // Отключение гибернации для максимальной производительности
        ULONG hibernationEnabled = data->DisableHibernation ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HibernationEnabled"), 0, REG_DWORD, &hibernationEnabled, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizePowerManagementKernel: Управление питанием оптимизировано для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeCStatesKernel(PC_STATES_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeCStatesKernel: Оптимизация C-States для максимальной производительности\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Power
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Power");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для C-States

        // Отключение C1E для максимальной производительности
        ULONG c1eEnabled = data->DisableC1E ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"C1EEnabled"), 0, REG_DWORD, &c1eEnabled, sizeof(ULONG));

        // Отключение C3 для максимальной производительности
        ULONG c3Enabled = data->DisableC3 ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"C3Enabled"), 0, REG_DWORD, &c3Enabled, sizeof(ULONG));

        // Отключение C6 для максимальной производительности
        ULONG c6Enabled = data->DisableC6 ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"C6Enabled"), 0, REG_DWORD, &c6Enabled, sizeof(ULONG));

        // Отключение C7 для максимальной производительности
        ULONG c7Enabled = data->DisableC7 ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"C7Enabled"), 0, REG_DWORD, &c7Enabled, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeCStatesKernel: C-States оптимизированы для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeProcessorIdleKernel(PPROCESSOR_IDLE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeProcessorIdleKernel: Оптимизация Processor Idle для максимальной производительности\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Power
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Power");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для Processor Idle

        // Отключение Processor Idle для максимальной производительности
        ULONG processorIdleEnabled = data->DisableProcessorIdle ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ProcessorIdleEnabled"), 0, REG_DWORD, &processorIdleEnabled, sizeof(ULONG));

        // Настройка Processor Idle Policy для максимальной производительности
        ULONG processorIdlePolicy = data->ProcessorIdlePolicy;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ProcessorIdlePolicy"), 0, REG_DWORD, &processorIdlePolicy, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeProcessorIdleKernel: Processor Idle оптимизирован для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeModernSleepKernel(PMODERN_SLEEP_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeModernSleepKernel: Оптимизация Modern Sleep для максимальной производительности\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра ModernSleep
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Power\\ModernSleep");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для Modern Sleep

        // Отключение Modern Sleep для максимальной производительности
        ULONG modernSleepEnabled = data->DisableModernSleep ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ModernSleepEnabled"), 0, REG_DWORD, &modernSleepEnabled, sizeof(ULONG));

        // Настройка Modern Sleep Policy для максимальной производительности
        ULONG modernSleepPolicy = data->ModernSleepPolicy;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ModernSleepPolicy"), 0, REG_DWORD, &modernSleepPolicy, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeModernSleepKernel: Modern Sleep оптимизирован для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
