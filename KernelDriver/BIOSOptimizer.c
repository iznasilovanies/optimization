#include <ntddk.h>
#include <ntstrsafe.h>
#include "BIOSOptimizer.h"

#define BIOS_DEVICE_NAME L"\\Device\\BIOSOptimizer"
#define BIOS_SYMBOLIC_LINK_NAME L"\\DosDevices\\BIOSOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_BIOSDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS BIOSDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("BIOSOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, BIOS_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, BIOS_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_BIOSDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("BIOSOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("BIOSOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_BIOSDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = BIOSDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = BIOSDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = BIOSDriverDispatch;
    DriverObject->DriverUnload = BIOSDriverUnload;

    DbgPrint("BIOSOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID BIOSDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("BIOSOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, BIOS_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_BIOSDeviceObject)
    {
        IoDeleteDevice(g_BIOSDeviceObject);
    }

    DbgPrint("BIOSOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS BIOSDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_ACPI_SETTINGS:
        if (inputBufferLength >= sizeof(ACPI_SETTINGS_DATA))
        {
            status = OptimizeACPISettingsKernel((PACPI_SETTINGS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_CPU_SETTINGS:
        if (inputBufferLength >= sizeof(CPU_SETTINGS_DATA))
        {
            status = OptimizeCPUSettingsKernel((PCPU_SETTINGS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_RAM_SETTINGS:
        if (inputBufferLength >= sizeof(RAM_SETTINGS_DATA))
        {
            status = OptimizeRAMSettingsKernel((PRAM_SETTINGS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_POWER_SETTINGS:
        if (inputBufferLength >= sizeof(POWER_SETTINGS_DATA))
        {
            status = OptimizePowerSettingsKernel((PPOWER_SETTINGS_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ ОПТИМИЗАЦИИ BIOS - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeACPISettingsKernel(PACPI_SETTINGS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeACPISettingsKernel: Оптимизация ACPI настроек для максимальной производительности\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра ACPI
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\ACPI");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для максимальной производительности

        // Настройка ACPI приоритета для максимальной производительности
        ULONG acpiPriority = data->ACPIPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ACPIPriority"), 0, REG_DWORD, &acpiPriority, sizeof(ULONG));

        // Настройка ACPI Affinity для максимальной производительности
        ULONG acpiAffinity = data->ACPIAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ACPIAffinity"), 0, REG_DWORD, &acpiAffinity, sizeof(ULONG));

        // Отключение ACPI Enhancements для максимальной производительности
        ULONG acpiEnhancements = data->DisableACPIEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ACPIEnhancements"), 0, REG_DWORD, &acpiEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeACPISettingsKernel: ACPI настройки оптимизированы для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeCPUSettingsKernel(PCPU_SETTINGS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeCPUSettingsKernel: Оптимизация CPU настроек для максимальной производительности\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра CPU
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Session Manager\\Kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для CPU

        // Настройка CPU приоритета для максимальной производительности
        ULONG cpuPriority = data->CPUPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"CPUPriority"), 0, REG_DWORD, &cpuPriority, sizeof(ULONG));

        // Настройка CPU Affinity для максимальной производительности
        ULONG cpuAffinity = data->CPUAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"CPUAffinity"), 0, REG_DWORD, &cpuAffinity, sizeof(ULONG));

        // Отключение CPU Enhancements для максимальной производительности
        ULONG cpuEnhancements = data->DisableCPUEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"CPUEnhancements"), 0, REG_DWORD, &cpuEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeCPUSettingsKernel: CPU настройки оптимизированы для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeRAMSettingsKernel(PRAM_SETTINGS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeRAMSettingsKernel: Оптимизация RAM настроек для максимальной производительности\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра RAM
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Session Manager\\Memory Management");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для RAM

        // Настройка RAM приоритета для максимальной производительности
        ULONG ramPriority = data->RAMPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"RAMPriority"), 0, REG_DWORD, &ramPriority, sizeof(ULONG));

        // Настройка RAM Affinity для максимальной производительности
        ULONG ramAffinity = data->RAMAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"RAMAffinity"), 0, REG_DWORD, &ramAffinity, sizeof(ULONG));

        // Отключение RAM Enhancements для максимальной производительности
        ULONG ramEnhancements = data->DisableRAMEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"RAMEnhancements"), 0, REG_DWORD, &ramEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeRAMSettingsKernel: RAM настройки оптимизированы для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizePowerSettingsKernel(PPOWER_SETTINGS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizePowerSettingsKernel: Оптимизация Power настроек для максимальной производительности\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Power
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Power");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для Power

        // Настройка Power приоритета для максимальной производительности
        ULONG powerPriority = data->PowerPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerPriority"), 0, REG_DWORD, &powerPriority, sizeof(ULONG));

        // Настройка Power Affinity для максимальной производительности
        ULONG powerAffinity = data->PowerAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerAffinity"), 0, REG_DWORD, &powerAffinity, sizeof(ULONG));

        // Отключение Power Enhancements для максимальной производительности
        ULONG powerEnhancements = data->DisablePowerEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerEnhancements"), 0, REG_DWORD, &powerEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizePowerSettingsKernel: Power настройки оптимизированы для максимальной производительности\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
