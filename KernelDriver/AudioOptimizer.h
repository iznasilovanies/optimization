#pragma once

// Audio Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации аудио драйверов и MMCSS для минимальной задержки!

#include <ntddk.h>

// IOCTL коды для оптимизации аудио
#define IOCTL_OPTIMIZE_AUDIO_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1400, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_MMCSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1401, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1402, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_LATENCY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1403, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации аудио

// Структура для оптимизации аудио драйвера
typedef struct _AUDIO_DRIVER_DATA {
    BOOLEAN DisablePowerManagement;         // Отключить управление питанием
    BOOLEAN DisableAudioEnhancements;       // Отключить аудио улучшения
    BOOLEAN EnableExclusiveMode;            // Включить эксклюзивный режим
    ULONG BufferSize;                       // Размер буфера
    ULONG SampleRate;                       // Частота дискретизации
} AUDIO_DRIVER_DATA, *PAUDIO_DRIVER_DATA;

// Структура для оптимизации Audio MMCSS
typedef struct _AUDIO_MMCSS_DATA {
    BOOLEAN OptimizeAudioMMCSS;             // Оптимизировать Audio MMCSS
    BOOLEAN BackgroundOnly;                 // Только в фоне
    ULONG Priority;                         // Приоритет
    ULONG SchedulingCategory;               // Категория планирования
    ULONG GPUPriority;                      // GPU приоритет
} AUDIO_MMCSS_DATA, *PAUDIO_MMCSS_DATA;

// Структура для оптимизации аудио прерываний
typedef struct _AUDIO_INTERRUPTS_DATA {
    BOOLEAN OptimizeAudioInterrupts;        // Оптимизировать аудио прерывания
    BOOLEAN DisableInterruptCoalescing;     // Отключить coalescing прерываний
    ULONG InterruptAffinity;                // Affinity прерываний
    ULONG InterruptPriority;                // Приоритет прерываний
} AUDIO_INTERRUPTS_DATA, *PAUDIO_INTERRUPTS_DATA;

// Структура для оптимизации аудио задержки
typedef struct _AUDIO_LATENCY_DATA {
    BOOLEAN OptimizeAudioLatency;           // Оптимизировать аудио задержку
    ULONG Latency;                          // Задержка
    ULONG BufferCount;                      // Количество буферов
    ULONG TimerResolution;                  // Разрешение таймера
} AUDIO_LATENCY_DATA, *PAUDIO_LATENCY_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizeAudioDriverKernel(PAUDIO_DRIVER_DATA data);
NTSTATUS OptimizeAudioMMCSSKernel(PAUDIO_MMCSS_DATA data);
NTSTATUS OptimizeAudioInterruptsKernel(PAUDIO_INTERRUPTS_DATA data);
NTSTATUS OptimizeAudioLatencyKernel(PAUDIO_LATENCY_DATA data);
