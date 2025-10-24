#pragma once

// System Services Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации системных служб для минимальной задержки!

#include <ntddk.h>

// IOCTL коды для оптимизации системных служб
#define IOCTL_OPTIMIZE_DWM_SERVICE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1600, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_CSRSS_SERVICE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1601, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_INPUT_SERVICE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1602, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_SYSTEM_PROCESSES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1603, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации системных служб

// Структура для оптимизации DWM службы
typedef struct _DWM_SERVICE_DATA {
    BOOLEAN OptimizeDWMService;             // Оптимизировать DWM службу
    BOOLEAN DisableDWMEnhancements;         // Отключить DWM улучшения
    ULONG Priority;                         // Приоритет DWM
    ULONG Affinity;                         // Affinity DWM
} DWM_SERVICE_DATA, *PDWM_SERVICE_DATA;

// Структура для оптимизации CSRSS службы
typedef struct _CSRSS_SERVICE_DATA {
    BOOLEAN OptimizeCSRSSService;           // Оптимизировать CSRSS службу
    BOOLEAN DisableCSRSSEnhancements;       // Отключить CSRSS улучшения
    ULONG Priority;                         // Приоритет CSRSS
    ULONG Affinity;                         // Affinity CSRSS
} CSRSS_SERVICE_DATA, *PCSRSS_SERVICE_DATA;

// Структура для оптимизации Game Input службы
typedef struct _GAME_INPUT_SERVICE_DATA {
    BOOLEAN OptimizeGameInputService;       // Оптимизировать Game Input службу
    BOOLEAN DisableGameInputEnhancements;   // Отключить Game Input улучшения
    ULONG Priority;                         // Приоритет Game Input
    ULONG Affinity;                         // Affinity Game Input
} GAME_INPUT_SERVICE_DATA, *PGAME_INPUT_SERVICE_DATA;

// Структура для оптимизации системных процессов
typedef struct _SYSTEM_PROCESSES_DATA {
    BOOLEAN OptimizeSystemProcesses;        // Оптимизировать системные процессы
    BOOLEAN DisableSystemProcessEnhancements; // Отключить улучшения системных процессов
    ULONG SystemProcessPriority;            // Приоритет системных процессов
    ULONG SystemProcessAffinity;            // Affinity системных процессов
} SYSTEM_PROCESSES_DATA, *PSYSTEM_PROCESSES_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizeDWMServiceKernel(PDWM_SERVICE_DATA data);
NTSTATUS OptimizeCSRSSServiceKernel(PCSRSS_SERVICE_DATA data);
NTSTATUS OptimizeGameInputServiceKernel(PGAME_INPUT_SERVICE_DATA data);
NTSTATUS OptimizeSystemProcessesKernel(PSYSTEM_PROCESSES_DATA data);
