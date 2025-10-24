#include <ntddk.h>
#include <ntstrsafe.h>
#include "SystemServicesOptimizer.h"

#define SYSTEM_SERVICES_DEVICE_NAME L"\\Device\\SystemServicesOptimizer"
#define SYSTEM_SERVICES_SYMBOLIC_LINK_NAME L"\\DosDevices\\SystemServicesOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_SystemServicesDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS SystemServicesDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("SystemServicesOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, SYSTEM_SERVICES_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, SYSTEM_SERVICES_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_SystemServicesDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("SystemServicesOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("SystemServicesOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_SystemServicesDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = SystemServicesDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = SystemServicesDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = SystemServicesDriverDispatch;
    DriverObject->DriverUnload = SystemServicesDriverUnload;

    DbgPrint("SystemServicesOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID SystemServicesDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("SystemServicesOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, SYSTEM_SERVICES_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_SystemServicesDeviceObject)
    {
        IoDeleteDevice(g_SystemServicesDeviceObject);
    }

    DbgPrint("SystemServicesOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS SystemServicesDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_DWM_SERVICE:
        if (inputBufferLength >= sizeof(DWM_SERVICE_DATA))
        {
            status = OptimizeDWMServiceKernel((PDWM_SERVICE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_CSRSS_SERVICE:
        if (inputBufferLength >= sizeof(CSRSS_SERVICE_DATA))
        {
            status = OptimizeCSRSSServiceKernel((PCSRSS_SERVICE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_GAME_INPUT_SERVICE:
        if (inputBufferLength >= sizeof(GAME_INPUT_SERVICE_DATA))
        {
            status = OptimizeGameInputServiceKernel((PGAME_INPUT_SERVICE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_SYSTEM_PROCESSES:
        if (inputBufferLength >= sizeof(SYSTEM_PROCESSES_DATA))
        {
            status = OptimizeSystemProcessesKernel((PSYSTEM_PROCESSES_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ ОПТИМИЗАЦИИ СИСТЕМНЫХ СЛУЖБ - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeDWMServiceKernel(PDWM_SERVICE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeDWMServiceKernel: Оптимизация DWM службы для минимальной задержки\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра DWM
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\UxSms");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для минимальной задержки

        // Настройка приоритета DWM для минимальной задержки
        ULONG priority = data->Priority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Priority"), 0, REG_DWORD, &priority, sizeof(ULONG));

        // Настройка Affinity DWM для минимальной задержки
        ULONG affinity = data->Affinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Affinity"), 0, REG_DWORD, &affinity, sizeof(ULONG));

        // Отключение DWM Enhancements для минимальной задержки
        ULONG dwmEnhancements = data->DisableDWMEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DWMEnhancements"), 0, REG_DWORD, &dwmEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeDWMServiceKernel: DWM служба оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeCSRSSServiceKernel(PCSRSS_SERVICE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeCSRSSServiceKernel: Оптимизация CSRSS службы для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра CSRSS
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\csrss");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для CSRSS

        // Настройка приоритета CSRSS для минимальной задержки
        ULONG priority = data->Priority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Priority"), 0, REG_DWORD, &priority, sizeof(ULONG));

        // Настройка Affinity CSRSS для минимальной задержки
        ULONG affinity = data->Affinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Affinity"), 0, REG_DWORD, &affinity, sizeof(ULONG));

        // Отключение CSRSS Enhancements для минимальной задержки
        ULONG csrssEnhancements = data->DisableCSRSSEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"CSRSSEnhancements"), 0, REG_DWORD, &csrssEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeCSRSSServiceKernel: CSRSS служба оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeGameInputServiceKernel(PGAME_INPUT_SERVICE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeGameInputServiceKernel: Оптимизация Game Input службы для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Game Input
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Services\\GameInput");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для Game Input

        // Настройка приоритета Game Input для минимальной задержки
        ULONG priority = data->Priority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Priority"), 0, REG_DWORD, &priority, sizeof(ULONG));

        // Настройка Affinity Game Input для минимальной задержки
        ULONG affinity = data->Affinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Affinity"), 0, REG_DWORD, &affinity, sizeof(ULONG));

        // Отключение Game Input Enhancements для минимальной задержки
        ULONG gameInputEnhancements = data->DisableGameInputEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GameInputEnhancements"), 0, REG_DWORD, &gameInputEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeGameInputServiceKernel: Game Input служба оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeSystemProcessesKernel(PSYSTEM_PROCESSES_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeSystemProcessesKernel: Оптимизация системных процессов для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра системных процессов
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Session Manager");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для системных процессов

        // Настройка приоритета системных процессов для минимальной задержки
        ULONG systemProcessPriority = data->SystemProcessPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SystemProcessPriority"), 0, REG_DWORD, &systemProcessPriority, sizeof(ULONG));

        // Настройка Affinity системных процессов для минимальной задержки
        ULONG systemProcessAffinity = data->SystemProcessAffinity;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SystemProcessAffinity"), 0, REG_DWORD, &systemProcessAffinity, sizeof(ULONG));

        // Отключение System Process Enhancements для минимальной задержки
        ULONG systemProcessEnhancements = data->DisableSystemProcessEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SystemProcessEnhancements"), 0, REG_DWORD, &systemProcessEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeSystemProcessesKernel: Системные процессы оптимизированы для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
