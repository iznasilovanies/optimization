#pragma once

// USB Controller Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации нативных USB контроллеров Windows БЕЗ ASMedia драйверов!

#include <ntddk.h>

// IOCTL коды для оптимизации USB контроллеров
#define IOCTL_OPTIMIZE_USB_POWER_MANAGEMENT CTL_CODE(FILE_DEVICE_UNKNOWN, 0xD00, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_USB_INTERRUPT_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xD01, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_USB_SELECTIVE_SUSPEND CTL_CODE(FILE_DEVICE_UNKNOWN, 0xD02, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_USB_LOW_LATENCY CTL_CODE(FILE_DEVICE_UNKNOWN, 0xD03, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации USB контроллеров

// Структура для оптимизации управления питанием USB
typedef struct _USB_POWER_MANAGEMENT_DATA {
    BOOLEAN DisableSelectiveSuspend;    // Отключить selective suspend
    ULONG IdleTimeout;                  // Таймаут простоя перед suspend
} USB_POWER_MANAGEMENT_DATA, *PUSB_POWER_MANAGEMENT_DATA;

// Структура для оптимизации настроек прерываний USB
typedef struct _USB_INTERRUPT_SETTINGS_DATA {
    BOOLEAN DisableInterruptModeration; // Отключить модерацию прерываний
    BOOLEAN EnableMSIMode;              // Включить MSI режим
    ULONG InterruptPriority;            // Приоритет прерываний
} USB_INTERRUPT_SETTINGS_DATA, *PUSB_INTERRUPT_SETTINGS_DATA;

// Структура для оптимизации selective suspend USB
typedef struct _USB_SELECTIVE_SUSPEND_DATA {
    BOOLEAN DisableSelectiveSuspend;    // Отключить selective suspend
    ULONG IdleCheckInterval;            // Интервал проверки idle состояния
} USB_SELECTIVE_SUSPEND_DATA, *PUSB_SELECTIVE_SUSPEND_DATA;

// Структура для оптимизации USB для низкой задержки
typedef struct _USB_LOW_LATENCY_DATA {
    BOOLEAN DisablePowerManagement;     // Отключить управление питанием
    BOOLEAN DisableCoalescing;          // Отключить coalescing
    ULONG InterruptPriority;            // Приоритет прерываний
} USB_LOW_LATENCY_DATA, *PUSB_LOW_LATENCY_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizeUSBPowerManagementKernel(PUSB_POWER_MANAGEMENT_DATA data);
NTSTATUS OptimizeUSBInterruptSettingsKernel(PUSB_INTERRUPT_SETTINGS_DATA data);
NTSTATUS OptimizeUSBSelectiveSuspendKernel(PUSB_SELECTIVE_SUSPEND_DATA data);
NTSTATUS OptimizeUSBLowLatencyKernel(PUSB_LOW_LATENCY_DATA data);
