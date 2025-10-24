#pragma once

// Power Management Driver Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации управления питанием для максимальной производительности!

#include <ntddk.h>

// IOCTL коды для оптимизации управления питанием
#define IOCTL_OPTIMIZE_POWER_MANAGEMENT CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1100, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_C_STATES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1101, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_PROCESSOR_IDLE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1102, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_MODERN_SLEEP CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1103, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации управления питанием

// Структура для оптимизации управления питанием
typedef struct _POWER_MANAGEMENT_DATA {
    BOOLEAN DisablePowerManagement;         // Отключить управление питанием
    BOOLEAN DisableSleep;                   // Отключить спящий режим
    BOOLEAN DisableHibernation;             // Отключить гибернацию
} POWER_MANAGEMENT_DATA, *PPOWER_MANAGEMENT_DATA;

// Структура для оптимизации C-States
typedef struct _C_STATES_DATA {
    BOOLEAN DisableC1E;                     // Отключить C1E
    BOOLEAN DisableC3;                      // Отключить C3
    BOOLEAN DisableC6;                      // Отключить C6
    BOOLEAN DisableC7;                      // Отключить C7
} C_STATES_DATA, *PC_STATES_DATA;

// Структура для оптимизации Processor Idle
typedef struct _PROCESSOR_IDLE_DATA {
    BOOLEAN DisableProcessorIdle;           // Отключить Processor Idle
    ULONG ProcessorIdlePolicy;              // Политика Processor Idle
} PROCESSOR_IDLE_DATA, *PPROCESSOR_IDLE_DATA;

// Структура для оптимизации Modern Sleep
typedef struct _MODERN_SLEEP_DATA {
    BOOLEAN DisableModernSleep;             // Отключить Modern Sleep
    ULONG ModernSleepPolicy;                // Политика Modern Sleep
} MODERN_SLEEP_DATA, *PMODERN_SLEEP_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizePowerManagementKernel(PPOWER_MANAGEMENT_DATA data);
NTSTATUS OptimizeCStatesKernel(PC_STATES_DATA data);
NTSTATUS OptimizeProcessorIdleKernel(PPROCESSOR_IDLE_DATA data);
NTSTATUS OptimizeModernSleepKernel(PMODERN_SLEEP_DATA data);
