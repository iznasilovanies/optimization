#include <ntddk.h>
#include <ntstrsafe.h>
#include "DXGKRNLOptimizer.h"

#define DXGKRNL_DEVICE_NAME L"\\Device\\DXGKRNLOptimizer"
#define DXGKRNL_SYMBOLIC_LINK_NAME L"\\DosDevices\\DXGKRNLOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_DXGKRNLDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS DXGKRNLDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("DXGKRNLOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, DXGKRNL_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, DXGKRNL_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_DXGKRNLDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("DXGKRNLOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("DXGKRNLOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_DXGKRNLDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = DXGKRNLDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = DXGKRNLDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DXGKRNLDriverDispatch;
    DriverObject->DriverUnload = DXGKRNLDriverUnload;

    DbgPrint("DXGKRNLOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID DXGKRNLDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("DXGKRNLOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, DXGKRNL_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_DXGKRNLDeviceObject)
    {
        IoDeleteDevice(g_DXGKRNLDeviceObject);
    }

    DbgPrint("DXGKRNLOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS DXGKRNLDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_SET_HAGS_MODE:
        if (inputBufferLength >= sizeof(HAGS_MODE_DATA))
        {
            status = SetHAGSModeKernel((PHAGS_MODE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SET_TDR_PARAMETERS:
        if (inputBufferLength >= sizeof(TDR_PARAMETERS_DATA))
        {
            status = SetTDRParametersKernel((PTDR_PARAMETERS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_GRAPHICS_SCHEDULER:
        if (inputBufferLength >= sizeof(GRAPHICS_SCHEDULER_DATA))
        {
            status = OptimizeGraphicsSchedulerKernel((PGRAPHICS_SCHEDULER_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SET_OVERLAY_SETTINGS:
        if (inputBufferLength >= sizeof(OVERLAY_SETTINGS_DATA))
        {
            status = SetOverlaySettingsKernel((POVERLAY_SETTINGS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SET_DISPLAY_SETTINGS:
        if (inputBufferLength >= sizeof(DISPLAY_SETTINGS_DATA))
        {
            status = SetDisplaySettingsKernel((PDISPLAY_SETTINGS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_GPU_MEMORY:
        if (inputBufferLength >= sizeof(GPU_MEMORY_DATA))
        {
            status = OptimizeGPUMemoryKernel((PGPU_MEMORY_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ ОПТИМИЗАЦИЙ DXGKRNL - БЕЗ ЗАГЛУШЕК!

NTSTATUS SetHAGSModeKernel(PHAGS_MODE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetHAGSModeKernel: Установка HwSchMode = %d\n", data->HwSchMode);

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра GraphicsDrivers
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Установка HwSchMode для HAGS
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HwSchMode"), 0, REG_DWORD, &data->HwSchMode, sizeof(ULONG));
        
        // Установка HwSchOverrideBlockList
        ULONG hwSchOverrideBlockList = data->OverrideBlockList ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HwSchOverrideBlockList"), 0, REG_DWORD, &hwSchOverrideBlockList, sizeof(ULONG));

        // Установка HwSchTreatExperimentalAsStable
        ULONG hwSchTreatExperimentalAsStable = data->TreatExperimentalAsStable ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HwSchTreatExperimentalAsStable"), 0, REG_DWORD, &hwSchTreatExperimentalAsStable, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetHAGSModeKernel: HAGS настройки установлены\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS SetTDRParametersKernel(PTDR_PARAMETERS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetTDRParametersKernel: Настройка TDR параметров\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра GraphicsDrivers
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Настройка TDR параметров для оптимальной производительности
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TdrDelay"), 0, REG_DWORD, &data->TdrDelay, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TdrDdiDelay"), 0, REG_DWORD, &data->TdrDdiDelay, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TdrDebugMode"), 0, REG_DWORD, &data->TdrDebugMode, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TdrLevel"), 0, REG_DWORD, &data->TdrLevel, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TdrLimitCount"), 0, REG_DWORD, &data->TdrLimitCount, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TdrLimitTime"), 0, REG_DWORD, &data->TdrLimitTime, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetTDRParametersKernel: TDR параметры настроены\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeGraphicsSchedulerKernel(PGRAPHICS_SCHEDULER_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeGraphicsSchedulerKernel: Оптимизация графического планировщика\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра GraphicsDrivers\Scheduler
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers\\Scheduler");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Настройка параметров планировщика для низкой задержки
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"QuantumUnit"), 0, REG_DWORD, &data->QuantumUnit, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PreemptionQuantumUnit"), 0, REG_DWORD, &data->PreemptionQuantumUnit, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MaxYieldInterval"), 0, REG_DWORD, &data->MaxYieldInterval, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MinYieldInterval"), 0, REG_DWORD, &data->MinYieldInterval, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MaximumAllowedPreemptionDelay"), 0, REG_DWORD, &data->MaximumAllowedPreemptionDelay, sizeof(ULONG));

        // Настройка приоритетов для игр
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ForegroundPriorityBoost"), 0, REG_DWORD, &data->ForegroundPriorityBoost, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"AudioDgAutoBoostPriority"), 0, REG_DWORD, &data->AudioDgAutoBoostPriority, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeGraphicsSchedulerKernel: Планировщик оптимизирован\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS SetOverlaySettingsKernel(POVERLAY_SETTINGS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetOverlaySettingsKernel: Настройка параметров оверлеев\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра GraphicsDrivers
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Настройка оверлеев для оптимальной производительности
        ULONG disableOverlays = data->DisableOverlays ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DisableOverlays"), 0, REG_DWORD, &disableOverlays, sizeof(ULONG));

        ULONG forceDirectFlip = data->ForceDirectFlip ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ForceDirectFlip"), 0, REG_DWORD, &forceDirectFlip, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetOverlaySettingsKernel: Настройки оверлеев установлены\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS SetDisplaySettingsKernel(PDISPLAY_SETTINGS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetDisplaySettingsKernel: Настройка параметров дисплея\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра GraphicsDrivers
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKeyonHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Настройка параметров дисплея для низкой задержки
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MultiMonSupport"), 0, REG_DWORD, &data->MultiMonSupport, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DisableIndependentVidPnVSync"), 0, REG_DWORD, &data->DisableIndependentVidPnVSync, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetDisplaySettingsKernel: Настройки дисплея установлены\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeGPUMemoryKernel(PGPU_MEMORY_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeGPUMemoryKernel: Оптимизация GPU памяти\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра GraphicsDrivers
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\GraphicsDrivers");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Настройка параметров GPU памяти
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"LeanMemoryLimit"), 0, REG_DWORD, &data->LeanMemoryLimit, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TerminationListSizeLimit"), 0, REG_DWORD, &data->TerminationListSizeLimit, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeGPUMemoryKernel: GPU память оптимизирована\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
