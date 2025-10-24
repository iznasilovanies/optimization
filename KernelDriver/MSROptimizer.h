#pragma once

// MSR Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на прямом управлении MSR регистрами процессора для максимальной производительности!

#include <ntddk.h>

// IOCTL коды для оптимизации MSR
#define IOCTL_READ_MSR CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1200, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_WRITE_MSR CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1201, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_C_STATES_MSR CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1202, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_P_STATES_MSR CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1203, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_TURBO_BOOST_MSR CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1204, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации MSR

// Структура для чтения MSR
typedef struct _MSR_READ_DATA {
    ULONG MSRRegister;                      // Номер MSR регистра
} MSR_READ_DATA, *PMSR_READ_DATA;

// Структура для записи MSR
typedef struct _MSR_WRITE_DATA {
    ULONG MSRRegister;                      // Номер MSR регистра
    ULONG64 Value;                          // Значение для записи
} MSR_WRITE_DATA, *PMSR_WRITE_DATA;

// Структура для оптимизации C-States через MSR
typedef struct _C_STATES_MSR_DATA {
    BOOLEAN DisableC1E;                     // Отключить C1E
    BOOLEAN DisableC3;                      // Отключить C3
    BOOLEAN DisableC6;                      // Отключить C6
    BOOLEAN DisableC7;                      // Отключить C7
} C_STATES_MSR_DATA, *PC_STATES_MSR_DATA;

// Структура для оптимизации P-States через MSR
typedef struct _P_STATES_MSR_DATA {
    BOOLEAN DisableSpeedStep;               // Отключить SpeedStep
    BOOLEAN DisableTurboBoost;              // Отключить TurboBoost
} P_STATES_MSR_DATA, *PP_STATES_MSR_DATA;

// Структура для оптимизации Turbo Boost через MSR
typedef struct _TURBO_BOOST_MSR_DATA {
    BOOLEAN EnableTurboBoost;               // Включить TurboBoost
    BOOLEAN OptimizeTurboBoost;             // Оптимизировать TurboBoost
} TURBO_BOOST_MSR_DATA, *PTURBO_BOOST_MSR_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS ReadMSRKernel(PMSR_READ_DATA data, PULONG64 value);
NTSTATUS WriteMSRKernel(PMSR_WRITE_DATA data);
NTSTATUS OptimizeCStatesMSRKernel(PC_STATES_MSR_DATA data);
NTSTATUS OptimizePStatesMSRKernel(PP_STATES_MSR_DATA data);
NTSTATUS OptimizeTurboBoostMSRKernel(PTURBO_BOOST_MSR_DATA data);
