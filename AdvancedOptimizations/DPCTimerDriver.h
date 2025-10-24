#pragma once

// DPC Timer Driver Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации DPC и системных таймеров для минимальной задержки!

#include <windows.h>

// IOCTL коды для оптимизации DPC и таймеров
#define IOCTL_OPTIMIZE_SYSTEM_TIMER_RESOLUTION CTL_CODE(FILE_DEVICE_UNKNOWN, 0xF00, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_DPC_TIMING CTL_CODE(FILE_DEVICE_UNKNOWN, 0xF01, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_TIMER_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xF02, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_QUANTUM_END_TIMER CTL_CODE(FILE_DEVICE_UNKNOWN, 0xF03, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации DPC и таймеров

// Структура для оптимизации разрешения системного таймера
typedef struct _SYSTEM_TIMER_RESOLUTION_DATA {
    BOOLEAN OptimizeTimerResolution;        // Оптимизировать разрешение таймера
    BOOLEAN OptimizeGlobalRequests;         // Оптимизировать глобальные запросы
    ULONG GlobalTimerResolutionRequests;    // Глобальные запросы разрешения таймера
    ULONG SerializeTimerExpiration;         // Сериализация истечения таймера
} SYSTEM_TIMER_RESOLUTION_DATA, *PSYSTEM_TIMER_RESOLUTION_DATA;

// Структура для оптимизации DPC тайминга
typedef struct _DPC_TIMING_DATA {
    BOOLEAN OptimizeDPCTiming;              // Оптимизировать DPC тайминг
    BOOLEAN OptimizeDPCBatching;            // Оптимизировать DPC батчинг
    ULONG DPCTimeout;                       // DPC таймаут
    ULONG DPCBatching;                      // DPC батчинг
    ULONG DPCPriority;                      // DPC приоритет
} DPC_TIMING_DATA, *PDPC_TIMING_DATA;

// Структура для оптимизации таймерных прерываний
typedef struct _TIMER_INTERRUPTS_DATA {
    BOOLEAN OptimizeTimerInterrupts;        // Оптимизировать таймерные прерывания
    BOOLEAN OptimizeTimerResolution;        // Оптимизировать разрешение таймера
    ULONG TimerResolution;                  // Разрешение таймера
    ULONG TimerQuantum;                     // Квант таймера
    ULONG TimerInterrupts;                  // Таймерные прерывания
} TIMER_INTERRUPTS_DATA, *PTIMER_INTERRUPTS_DATA;

// Структура для оптимизации QuantumEndTimer
typedef struct _QUANTUM_END_TIMER_DATA {
    BOOLEAN OptimizeQuantumEndTimer;        // Оптимизировать QuantumEndTimer
    BOOLEAN OptimizeKeQuantumEndTimer;      // Оптимизировать KeQuantumEndTimer
    ULONG KeQuantumEndTimerIncrement;       // Инкремент KeQuantumEndTimer
    ULONG QuantumEndTimer;                  // QuantumEndTimer
} QUANTUM_END_TIMER_DATA, *PQUANTUM_END_TIMER_DATA;

#ifdef __cplusplus
extern "C" {
#endif

// Основная функция для применения всех DPC и таймер оптимизаций
__declspec(dllexport) bool ApplyAllDPCTimerOptimizations();

// Индивидуальные функции DPC и таймер оптимизации
__declspec(dllexport) bool OptimizeSystemTimerResolutionReal();
__declspec(dllexport) bool OptimizeDPCTimingReal();
__declspec(dllexport) bool OptimizeTimerInterruptsReal();
__declspec(dllexport) bool OptimizeQuantumEndTimerReal();

#ifdef __cplusplus
}
#endif
