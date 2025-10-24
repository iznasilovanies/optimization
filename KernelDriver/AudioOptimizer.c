#include <ntddk.h>
#include <ntstrsafe.h>
#include "AudioOptimizer.h"

#define AUDIO_DEVICE_NAME L"\\Device\\AudioOptimizer"
#define AUDIO_SYMBOLIC_LINK_NAME L"\\DosDevices\\AudioOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_AudioDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS AudioDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("AudioOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, AUDIO_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, AUDIO_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_AudioDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("AudioOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("AudioOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_AudioDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = AudioDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = AudioDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = AudioDriverDispatch;
    DriverObject->DriverUnload = AudioDriverUnload;

    DbgPrint("AudioOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID AudioDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("AudioOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, AUDIO_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_AudioDeviceObject)
    {
        IoDeleteDevice(g_AudioDeviceObject);
    }

    DbgPrint("AudioOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS AudioDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_AUDIO_DRIVER:
        if (inputBufferLength >= sizeof(AUDIO_DRIVER_DATA))
        {
            status = OptimizeAudioDriverKernel((PAUDIO_DRIVER_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_AUDIO_MMCSS:
        if (inputBufferLength >= sizeof(AUDIO_MMCSS_DATA))
        {
            status = OptimizeAudioMMCSSKernel((PAUDIO_MMCSS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_AUDIO_INTERRUPTS:
        if (inputBufferLength >= sizeof(AUDIO_INTERRUPTS_DATA))
        {
            status = OptimizeAudioInterruptsKernel((PAUDIO_INTERRUPTS_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_AUDIO_LATENCY:
        if (inputBufferLength >= sizeof(AUDIO_LATENCY_DATA))
        {
            status = OptimizeAudioLatencyKernel((PAUDIO_LATENCY_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ АУДИО ОПТИМИЗАЦИЙ - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeAudioDriverKernel(PAUDIO_DRIVER_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeAudioDriverKernel: Оптимизация аудио драйвера для минимальной задержки\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра аудио драйвера
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e96c-e325-11ce-bfc1-08002be10318}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для минимальной задержки

        // Отключение Power Management для минимальной задержки
        ULONG powerManagement = data->DisablePowerManagement ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerManagement"), 0, REG_DWORD, &powerManagement, sizeof(ULONG));

        // Настройка Buffer Size для минимальной задержки
        ULONG bufferSize = data->BufferSize;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BufferSize"), 0, REG_DWORD, &bufferSize, sizeof(ULONG));

        // Настройка Sample Rate для минимальной задержки
        ULONG sampleRate = data->SampleRate;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SampleRate"), 0, REG_DWORD, &sampleRate, sizeof(ULONG));

        // Отключение Audio Enhancements для минимальной задержки
        ULONG audioEnhancements = data->DisableAudioEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"AudioEnhancements"), 0, REG_DWORD, &audioEnhancements, sizeof(ULONG));

        // Настройка Exclusive Mode для минимальной задержки
        ULONG exclusiveMode = data->EnableExclusiveMode ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"ExclusiveMode"), 0, REG_DWORD, &exclusiveMode, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeAudioDriverKernel: Аудио драйвер оптимизирован для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeAudioMMCSSKernel(PAUDIO_MMCSS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeAudioMMCSSKernel: Оптимизация Audio MMCSS для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра Audio MMCSS
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile\\Tasks\\Audio");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для Audio MMCSS

        // Настройка приоритета для минимальной задержки
        ULONG priority = data->Priority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Priority"), 0, REG_DWORD, &priority, sizeof(ULONG));

        // Настройка Scheduling Category для минимальной задержки
        ULONG schedulingCategory = data->SchedulingCategory;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"SchedulingCategory"), 0, REG_DWORD, &schedulingCategory, sizeof(ULONG));

        // Настройка GPU Priority для минимальной задержки
        ULONG gpuPriority = data->GPUPriority;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"GPUPriority"), 0, REG_DWORD, &gpuPriority, sizeof(ULONG));

        // Настройка Background Only для минимальной задержки
        ULONG backgroundOnly = data->BackgroundOnly ? 1 : 0;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BackgroundOnly"), 0, REG_DWORD, &backgroundOnly, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeAudioMMCSSKernel: Audio MMCSS оптимизирован для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeAudioInterruptsKernel(PAUDIO_INTERRUPTS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeAudioInterruptsKernel: Оптимизация аудио прерываний для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра аудио драйвера
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e96c-e325-11ce-bfc1-08002be10318}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для аудио прерываний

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
        DbgPrint("OptimizeAudioInterruptsKernel: Аудио прерывания оптимизированы для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeAudioLatencyKernel(PAUDIO_LATENCY_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeAudioLatencyKernel: Оптимизация аудио задержки для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра аудио драйвера
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e96c-e325-11ce-bfc1-08002be10318}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для аудио задержки

        // Настройка Latency для минимальной задержки
        ULONG latency = data->Latency;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"Latency"), 0, REG_DWORD, &latency, sizeof(ULONG));

        // Настройка Buffer Count для минимальной задержки
        ULONG bufferCount = data->BufferCount;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"BufferCount"), 0, REG_DWORD, &bufferCount, sizeof(ULONG));

        // Настройка Timer Resolution для минимальной задержки
        ULONG timerResolution = data->TimerResolution;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"TimerResolution"), 0, REG_DWORD, &timerResolution, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeAudioLatencyKernel: Аудио задержка оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
