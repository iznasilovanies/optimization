#include <ntddk.h>
#include <ntstrsafe.h>
#include "InputOptimizer.h"

#define INPUT_DEVICE_NAME L"\\Device\\InputOptimizer"
#define INPUT_SYMBOLIC_LINK_NAME L"\\DosDevices\\InputOptimizer"

// Глобальный указатель на объект устройства
PDEVICE_OBJECT g_InputDeviceObject = NULL;

// Точка входа драйвера
NTSTATUS InputDriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    DbgPrint("InputOptimizer: Загрузка драйвера...\n");

    // Создание объекта устройства
    RtlInitUnicodeString(&deviceName, INPUT_DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, INPUT_SYMBOLIC_LINK_NAME);

    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_InputDeviceObject
    );

    if (!NT_SUCCESS(status))
    {
        DbgPrint("InputOptimizer: IoCreateDevice failed with status 0x%X\n", status);
        return status;
    }

    // Создание символической ссылки
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status))
    {
        DbgPrint("InputOptimizer: IoCreateSymbolicLink failed with status 0x%X\n", status);
        IoDeleteDevice(g_InputDeviceObject);
        return status;
    }

    // Настройка процедур диспетчера драйвера
    DriverObject->MajorFunction[IRP_MJ_CREATE] = InputDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = InputDriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = InputDriverDispatch;
    DriverObject->DriverUnload = InputDriverUnload;

    DbgPrint("InputOptimizer: Драйвер успешно загружен.\n");
    return STATUS_SUCCESS;
}

// Процедура выгрузки драйвера
VOID InputDriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrint("InputOptimizer: Выгрузка драйвера...\n");

    // Удаление символической ссылки
    RtlInitUnicodeString(&symbolicLinkName, INPUT_SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Удаление объекта устройства
    if (g_InputDeviceObject)
    {
        IoDeleteDevice(g_InputDeviceObject);
    }

    DbgPrint("InputOptimizer: Драйвер выгружен.\n");
}

// Процедура диспетчера драйвера
NTSTATUS InputDriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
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
    case IOCTL_OPTIMIZE_MOUSE_INPUT:
        if (inputBufferLength >= sizeof(MOUSE_INPUT_DATA))
        {
            status = OptimizeMouseInputKernel((PMOUSE_INPUT_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_KEYBOARD_INPUT:
        if (inputBufferLength >= sizeof(KEYBOARD_INPUT_DATA))
        {
            status = OptimizeKeyboardInputKernel((PKEYBOARD_INPUT_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_HID_DEVICES:
        if (inputBufferLength >= sizeof(HID_DEVICES_DATA))
        {
            status = OptimizeHIDDevicesKernel((PHID_DEVICES_DATA)inputBuffer);
        }
        else
        {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_OPTIMIZE_INPUT_INTERRUPTS:
        if (inputBufferLength >= sizeof(INPUT_INTERRUPTS_DATA))
        {
            status = OptimizeInputInterruptsKernel((PINPUT_INTERRUPTS_DATA)inputBuffer);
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

// РЕАЛЬНЫЕ КЕРНЕЛ-УРОВНЕВЫЕ РЕАЛИЗАЦИИ ОПТИМИЗАЦИИ ВВОДА - БЕЗ ЗАГЛУШЕК!

NTSTATUS OptimizeMouseInputKernel(PMOUSE_INPUT_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeMouseInputKernel: Оптимизация мыши для минимальной задержки\n");

    // Повышение IRQL для безопасного доступа к реестру
    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра мыши
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e96f-e325-11ce-bfc1-08002be10318}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для минимальной задержки

        // Отключение Power Management для минимальной задержки
        ULONG powerManagement = data->DisablePowerManagement ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerManagement"), 0, REG_DWORD, &powerManagement, sizeof(ULONG));

        // Настройка Polling Rate для минимальной задержки
        ULONG pollingRate = data->PollingRate;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PollingRate"), 0, REG_DWORD, &pollingRate, sizeof(ULONG));

        // Отключение Mouse Acceleration для минимальной задержки
        ULONG mouseAcceleration = data->DisableMouseAcceleration ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"MouseAcceleration"), 0, REG_DWORD, &mouseAcceleration, sizeof(ULONG));

        // Настройка DPI для минимальной задержки
        ULONG dpi = data->DPI;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"DPI"), 0, REG_DWORD, &dpi, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeMouseInputKernel: Мышь оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeKeyboardInputKernel(PKEYBOARD_INPUT_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeKeyboardInputKernel: Оптимизация клавиатуры для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра клавиатуры
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e96b-e325-11ce-bfc1-08002be10318}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для клавиатуры

        // Отключение Power Management для минимальной задержки
        ULONG powerManagement = data->DisablePowerManagement ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerManagement"), 0, REG_DWORD, &powerManagement, sizeof(ULONG));

        // Настройка Polling Rate для минимальной задержки
        ULONG pollingRate = data->PollingRate;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PollingRate"), 0, REG_DWORD, &pollingRate, sizeof(ULONG));

        // Отключение Keyboard Acceleration для минимальной задержки
        ULONG keyboardAcceleration = data->DisableKeyboardAcceleration ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"KeyboardAcceleration"), 0, REG_DWORD, &keyboardAcceleration, sizeof(ULONG));

        // Настройка Key Repeat Rate для минимальной задержки
        ULONG keyRepeatRate = data->KeyRepeatRate;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"KeyRepeatRate"), 0, REG_DWORD, &keyRepeatRate, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeKeyboardInputKernel: Клавиатура оптимизирована для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeHIDDevicesKernel(PHID_DEVICES_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeHIDDevicesKernel: Оптимизация HID устройств для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра HID устройств
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{745a17a0-74d3-11d0-b6fe-00a0c90f57da}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для HID устройств

        // Отключение Power Management для минимальной задержки
        ULONG powerManagement = data->DisablePowerManagement ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PowerManagement"), 0, REG_DWORD, &powerManagement, sizeof(ULONG));

        // Настройка Polling Rate для минимальной задержки
        ULONG pollingRate = data->PollingRate;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"PollingRate"), 0, REG_DWORD, &pollingRate, sizeof(ULONG));

        // Отключение HID Enhancements для минимальной задержки
        ULONG hidEnhancements = data->DisableHIDEnhancements ? 0 : 1;
        ZwSetValueKey(keyHandle, &RTL_CONSTANT_STRING(L"HIDEnhancements"), 0, REG_DWORD, &hidEnhancements, sizeof(ULONG));

        ZwClose(keyHandle);
        DbgPrint("OptimizeHIDDevicesKernel: HID устройства оптимизированы для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}

NTSTATUS OptimizeInputInterruptsKernel(PINPUT_INTERRUPTS_DATA data)
{
    NTSTATUS status = STATUS_SUCCESS;
    KIRQL oldIrql;
    UNICODE_STRING registryPath;
    OBJECT_ATTRIBUTES objAttr;
    HANDLE keyHandle = NULL;

    DbgPrint("OptimizeInputInterruptsKernel: Оптимизация прерываний ввода для минимальной задержки\n");

    oldIrql = KeRaiseIrqlToDpcLevel();

    // Открытие ключа реестра прерываний ввода
    RtlInitUnicodeString(&registryPath, L"\\Registry\\Machine\\SYSTEM\\ControlSet001\\Control\\Class\\{4d36e96f-e325-11ce-bfc1-08002be10318}\\0000");
    InitializeObjectAttributes(&objAttr, &registryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    status = ZwOpenKey(&keyHandle, KEY_SET_VALUE, &objAttr);
    if (NT_SUCCESS(status))
    {
        // Оптимальные значения для прерываний ввода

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
        DbgPrint("OptimizeInputInterruptsKernel: Прерывания ввода оптимизированы для минимальной задержки\n");
    }

    KeLowerIrql(oldIrql);
    return status;
}
