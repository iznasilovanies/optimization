#pragma once

// Input Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации устройств ввода для минимальной задержки!

#include <ntddk.h>

// IOCTL коды для оптимизации ввода
#define IOCTL_OPTIMIZE_MOUSE_INPUT CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1500, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_KEYBOARD_INPUT CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1501, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_HID_DEVICES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1502, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_INPUT_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1503, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации ввода

// Структура для оптимизации мыши
typedef struct _MOUSE_INPUT_DATA {
    BOOLEAN DisablePowerManagement;         // Отключить управление питанием
    BOOLEAN DisableMouseAcceleration;       // Отключить ускорение мыши
    ULONG PollingRate;                      // Частота опроса
    ULONG DPI;                              // DPI мыши
} MOUSE_INPUT_DATA, *PMOUSE_INPUT_DATA;

// Структура для оптимизации клавиатуры
typedef struct _KEYBOARD_INPUT_DATA {
    BOOLEAN DisablePowerManagement;         // Отключить управление питанием
    BOOLEAN DisableKeyboardAcceleration;    // Отключить ускорение клавиатуры
    ULONG PollingRate;                      // Частота опроса
    ULONG KeyRepeatRate;                    // Скорость повтора клавиш
} KEYBOARD_INPUT_DATA, *PKEYBOARD_INPUT_DATA;

// Структура для оптимизации HID устройств
typedef struct _HID_DEVICES_DATA {
    BOOLEAN DisablePowerManagement;         // Отключить управление питанием
    BOOLEAN DisableHIDEnhancements;         // Отключить HID улучшения
    ULONG PollingRate;                      // Частота опроса
} HID_DEVICES_DATA, *PHID_DEVICES_DATA;

// Структура для оптимизации прерываний ввода
typedef struct _INPUT_INTERRUPTS_DATA {
    BOOLEAN OptimizeInputInterrupts;        // Оптимизировать прерывания ввода
    BOOLEAN DisableInterruptCoalescing;     // Отключить coalescing прерываний
    ULONG InterruptAffinity;                // Affinity прерываний
    ULONG InterruptPriority;                // Приоритет прерываний
} INPUT_INTERRUPTS_DATA, *PINPUT_INTERRUPTS_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizeMouseInputKernel(PMOUSE_INPUT_DATA data);
NTSTATUS OptimizeKeyboardInputKernel(PKEYBOARD_INPUT_DATA data);
NTSTATUS OptimizeHIDDevicesKernel(PHID_DEVICES_DATA data);
NTSTATUS OptimizeInputInterruptsKernel(PINPUT_INTERRUPTS_DATA data);
