#pragma once

// Game Mode Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на специальном игровом режиме для максимальной производительности!

#include <ntddk.h>

// IOCTL коды для игрового режима
#define IOCTL_ENABLE_GAME_MODE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_PERFORMANCE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_LATENCY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_FRAMERATE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1803, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для игрового режима

// Структура для включения игрового режима
typedef struct _GAME_MODE_DATA {
    BOOLEAN EnableGameMode;                  // Включить игровой режим
    BOOLEAN DisableGameBar;                  // Отключить Game Bar
    ULONG GameModePriority;                  // Приоритет игрового режима
} GAME_MODE_DATA, *PGAME_MODE_DATA;

// Структура для оптимизации игровой производительности
typedef struct _GAME_PERFORMANCE_DATA {
    BOOLEAN OptimizeGamePerformance;         // Оптимизировать игровую производительность
    BOOLEAN DisableGamePerformanceEnhancements; // Отключить улучшения игровой производительности
    ULONG GamePerformancePriority;           // Приоритет игровой производительности
    ULONG GamePerformanceAffinity;           // Affinity игровой производительности
} GAME_PERFORMANCE_DATA, *PGAME_PERFORMANCE_DATA;

// Структура для оптимизации игровой задержки
typedef struct _GAME_LATENCY_DATA {
    BOOLEAN OptimizeGameLatency;             // Оптимизировать игровую задержку
    BOOLEAN DisableGameLatencyEnhancements;  // Отключить улучшения игровой задержки
    ULONG GameLatencyPriority;               // Приоритет игровой задержки
    ULONG GameLatencyAffinity;               // Affinity игровой задержки
} GAME_LATENCY_DATA, *PGAME_LATENCY_DATA;

// Структура для оптимизации игрового FPS
typedef struct _GAME_FRAMERATE_DATA {
    BOOLEAN OptimizeGameFramerate;           // Оптимизировать игровой FPS
    BOOLEAN DisableGameFramerateEnhancements; // Отключить улучшения игрового FPS
    ULONG GameFrameratePriority;             // Приоритет игрового FPS
    ULONG GameFramerateAffinity;             // Affinity игрового FPS
} GAME_FRAMERATE_DATA, *PGAME_FRAMERATE_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS EnableGameModeKernel(PGAME_MODE_DATA data);
NTSTATUS OptimizeGamePerformanceKernel(PGAME_PERFORMANCE_DATA data);
NTSTATUS OptimizeGameLatencyKernel(PGAME_LATENCY_DATA data);
NTSTATUS OptimizeGameFramerateKernel(PGAME_FRAMERATE_DATA data);
