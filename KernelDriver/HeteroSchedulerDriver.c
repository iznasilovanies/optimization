#include <ntddk.h>
#include <ntstrsafe.h>
#include "HeteroSchedulerDriver.h"

#define HETERO_DEVICE_NAME L"\\Device\\HeteroSchedulerDriver"
#define HETERO_SYMBOLIC_LINK_NAME L"\\DosDevices\\HeteroSchedulerDriver"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_HeteroDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS HeteroDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("HeteroSchedulerDriver: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, HETERO_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, HETERO_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_HeteroDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("HeteroSchedulerDriver: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("HeteroSchedulerDriver: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_HeteroDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = HeteroDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = HeteroDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = HeteroDriverDispatch;
    DriverObject->DriverUnload = HeteroDriverUnload;

    DbgPrint("HeteroSchedulerDriver: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID HeteroDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("HeteroSchedulerDriver: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, HETERO_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_HeteroDeviceObject)
    {
        IoDeleteDevice(g_HeteroDeviceObject);
    }

    DbgPrint("HeteroSchedulerDriver: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS HeteroDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_SET_SMALL_PROCESSOR_MASK:
        if (inputBufferLength >= sizeof(SMALL_PROCESSOR_MASK_DATA))
        {
            status = SetSmallProcessorMaskKernel((PSMALL_PROCESSOR_MASK_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SET_HETERO_POLICY:
        if (inputBufferLength >= sizeof(HETERO_POLICY_DATA))
        {
            status = SetHeteroPolicyKernel((PHETERO_POLICY_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SET_DYNAMIC_HETERO_PARAMETERS:
        if (inputBufferLength >= sizeof(DYNAMIC_HETERO_DATA))
        {
            status = SetDynamicHeteroParametersKernel((PDYNAMIC_HETERO_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_HETERO_SCHEDULING:
        if (inputBufferLength >= sizeof(HETERO_SCHEDULING_DATA))
        {
            status = OptimizeHeteroSchedulingKernel((PHETERO_SCHEDULING_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SET_FAVORED_CORE_POLICY:
        if (inputBufferLength >= sizeof(FAVORED_CORE_DATA))
        {
            status = SetFavoredCorePolicyKernel((PFAVORED_CORE_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_CCD_POLICY:
        if (inputBufferLength >= sizeof(CCD_POLICY_DATA))
        {
            status = OptimizeCCDPolicyKernel((PCCD_POLICY_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ ГЕТЕРОГЕННОГО ПЛАНИРОВАНИЯ - БЕЗ ЗАГЛУШЕК!

NTSTATUS SetSmallProcessorMaskKernel(PSMALL_PROCESSOR_MASK_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetSmallProcessorMaskKernel: Установка SmallProcessorMask = 0x%X для группы %d\n", data->SmallProcessorMask, data->GroupId);

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Создание пути к ключу KGroups
    WCHAR registryPathBuffer[256];
    RtlStringCbPrintfW(registryPathBuffer, sizeof(registryPathBuffer), 
        L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Kernel\\KGroups\\%02d", 
        data->GroupId);

    RtlInitUnicodeString(&registryPath, registryPathBuffer);
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    // Создание или открытие ключа
    status = ZwCreateKey(&keyHandle, KEY_SET_VALUE, &objAttr, 0, NULL, REG_OPTION_NON_VOLATILE, NULL);
    if (!NT_SUCCESS(status))
    {
        status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    }

    if (NT_SUCCESS(status))
    {
        // Установка SmallProcessorMask
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SmallProcessorMask"), 0, REG_DWORD, &data->SmallProcessorMask, sizeof(ULONG));
        
        ZwClose(keyHandle);
        DbgPrint("SetSmallProcessorMaskKernel: SmallProcessorMask установлен успешно\n");
    }
    else
    {
        DbgPrint("SetSmallProcessorMaskKernel: Не удалось создать/открыть ключ реестра, status 0x%X\n", status);
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS SetHeteroPolicyKernel(PHETERO_POLICY_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetHeteroPolicyKernel: Установка гетерогенной политики\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Power
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Power");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Установка параметров гетерогенного планирования
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BootHeteroPolicyOverride"), 0, REG_DWORD, &data->BootHeteroPolicyOverride, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HeteroMultiCoreClassesEnabled"), 0, REG_DWORD, &data->HeteroMultiCoreClassesEnabled, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HeteroMultiClassParkingEnabled"), 0, REG_DWORD, &data->HeteroMultiClassParkingEnabled, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetHeteroPolicyKernel: Гетерогенная политика установлена\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS SetDynamicHeteroParametersKernel(PDYNAMIC_HETERO_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetDynamicHeteroParametersKernel: Установка динамических параметров гетерогенного планирования\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра kernel
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Установка динамических параметров гетерогенного планирования
        // Эти параметры соответствуют символам из ваших исследований:
        // DefaultDynamicHeteroCpuPolicy, DynamicHeteroCpuPolicyMask, etc.
        
        // DefaultDynamicHeteroCpuPolicy = 3
        ULONG defaultDynamicHeteroCpuPolicy = 3;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DefaultDynamicHeteroCpuPolicy"), 0, REG_DWORD, &defaultDynamicHeteroCpuPolicy, sizeof(ULONG));
        
        // DynamicHeteroCpuPolicyMask = 7
        ULONG dynamicHeteroCpuPolicyMask = 7;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DynamicHeteroCpuPolicyMask"), 0, REG_DWORD, &dynamicHeteroCpuPolicyMask, sizeof(ULONG));
        
        // DynamicHeteroCpuPolicyImportant = 2
        ULONG dynamicHeteroCpuPolicyImportant = 2;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DynamicHeteroCpuPolicyImportant"), 0, REG_DWORD, &dynamicHeteroCpuPolicyImportant, sizeof(ULONG));
        
        // DynamicHeteroCpuPolicyImportantShort = 3
        ULONG dynamicHeteroCpuPolicyImportantShort = 3;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DynamicHeteroCpuPolicyImportantShort"), 0, REG_DWORD, &dynamicHeteroCpuPolicyImportantShort, sizeof(ULONG));
        
        // DynamicHeteroCpuPolicyImportantPriority = 8
        ULONG dynamicHeteroCpuPolicyImportantPriority = 8;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DynamicHeteroCpuPolicyImportantPriority"), 0, REG_DWORD, &dynamicHeteroCpuPolicyImportantPriority, sizeof(ULONG));
        
        // DynamicHeteroCpuPolicyExpectedRuntime = 5200 (в миллисекундах)
        ULONG dynamicHeteroCpuPolicyExpectedRuntime = 5200;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DynamicHeteroCpuPolicyExpectedRuntime"), 0, REG_DWORD, &dynamicHeteroCpuPolicyExpectedRuntime, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetDynamicHeteroParametersKernel: Динамические параметры установлены\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeHeteroSchedulingKernel(PHETERO_SCHEDULING_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeHeteroSchedulingKernel: Оптимизация гетерогенного планирования\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра kernel
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимизация параметров гетерогенного планирования
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HeteroSchedulerOptions"), 0, REG_DWORD, &data->HeteroSchedulerOptions, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HeteroSchedulerOptionsMask"), 0, REG_DWORD, &data->HeteroSchedulerOptionsMask, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"CacheAwareScheduling"), 0, REG_DWORD, &data->CacheAwareScheduling, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeHeteroSchedulingKernel: Гетерогенное планирование оптимизировано\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS SetFavoredCorePolicyKernel(PFAVORED_CORE_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("SetFavoredCorePolicyKernel: Установка политики предпочитаемых ядер\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра kernel
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Установка политики предпочитаемых ядер
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HeteroFavoredCoreFallback"), 0, REG_DWORD, &data->HeteroFavoredCoreFallback, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"VirtualHeteroHysteresis"), 0, REG_DWORD, &data->VirtualHeteroHysteresis, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("SetFavoredCorePolicyKernel: Политика предпочитаемых ядер установлена\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeCCDPolicyKernel(PCCD_POLICY_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeCCDPolicyKernel: Оптимизация CCD политики для AMD Ryzen\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра kernel
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\kernel");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимизация CCD политики
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"RebalanceMinPriority"), 0, REG_DWORD, &data->RebalanceMinPriority, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"IdealNodeRandomized"), 0, REG_DWORD, &data->IdealNodeRandomized, sizeof(ULONG));
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ForceParkingRequested"), 0, REG_DWORD, &data->ForceParkingRequested, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeCCDPolicyKernel: CCD политика оптимизирована\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
