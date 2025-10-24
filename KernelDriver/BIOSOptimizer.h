#pragma once

// BIOS Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации BIOS параметров для максимальной производительности!

#include <ntddk.h>

// IOCTL коды для оптимизации BIOS
#define IOCTL_OPTIMIZE_ACPI_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1700, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_CPU_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1701, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_RAM_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1702, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_POWER_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1703, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации BIOS

// Структура для оптимизации ACPI настроек
typedef struct _ACPI_SETTINGS_DATA {
    BOOLEAN OptimizeACPISettings;           // Оптимизировать ACPI настройки
    BOOLEAN DisableACPIEnhancements;        // Отключить ACPI улучшения
    ULONG ACPIPriority;                     // Приоритет ACPI
    ULONG ACPIAffinity;                     // Affinity ACPI
} ACPI_SETTINGS_DATA, *PACPI_SETTINGS_DATA;

// Структура для оптимизации CPU настроек
typedef struct _CPU_SETTINGS_DATA {
    BOOLEAN OptimizeCPUSettings;            // Оптимизировать CPU настройки
    BOOLEAN DisableCPUEnhancements;         // Отключить CPU улучшения
    ULONG CPUPriority;                      // Приоритет CPU
    ULONG CPUAffinity;                      // Affinity CPU
} CPU_SETTINGS_DATA, *PCPU_SETTINGS_DATA;

// Структура для оптимизации RAM настроек
typedef struct _RAM_SETTINGS_DATA {
    BOOLEAN OptimizeRAMSettings;            // Оптимизировать RAM настройки
    BOOLEAN DisableRAMEnhancements;         // Отключить RAM улучшения
    ULONG RAMPriority;                      // Приоритет RAM
    ULONG RAMAffinity;                      // Affinity RAM
} RAM_SETTINGS_DATA, *PRAM_SETTINGS_DATA;

// Структура для оптимизации Power настроек
typedef struct _POWER_SETTINGS_DATA {
    BOOLEAN OptimizePowerSettings;          // Оптимизировать Power настройки
    BOOLEAN DisablePowerEnhancements;       // Отключить Power улучшения
    ULONG PowerPriority;                    // Приоритет Power
    ULONG PowerAffinity;                    // Affinity Power
} POWER_SETTINGS_DATA, *PPOWER_SETTINGS_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizeACPISettingsKernel(PACPI_SETTINGS_DATA data);
NTSTATUS OptimizeCPUSettingsKernel(PCPU_SETTINGS_DATA data);
NTSTATUS OptimizeRAMSettingsKernel(PRAM_SETTINGS_DATA data);
NTSTATUS OptimizePowerSettingsKernel(PPOWER_SETTINGS_DATA data);
