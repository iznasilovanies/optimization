#pragma once

// StorPort Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации StorPort, STORNVME и NVMe параметров для низкой задержки!

#include <windows.h>

// IOCTL коды для оптимизации StorPort
#define IOCTL_OPTIMIZE_STORPORT_GLOBAL CTL_CODE(FILE_DEVICE_UNKNOWN, 0xE00, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_STORNVME_PARAMETERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xE01, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NVME_DEVICE_PARAMETERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xE02, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_DISK_PARAMETERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xE03, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации StorPort

// Структура для оптимизации глобальных параметров StorPort
typedef struct _STORPORT_GLOBAL_DATA {
    BOOLEAN OptimizeDPCCompletion;       // Оптимизировать DPC Completion Limit
    BOOLEAN DisableTelemetry;           // Отключить телеметрию
    BOOLEAN OptimizeHMB;                // Оптимизировать Host Memory Buffer
    ULONG DpcCompletionLimit;           // Лимит DPC Completion
} STORPORT_GLOBAL_DATA, *PSTORPORT_GLOBAL_DATA;

// Структура для оптимизации параметров STORNVME
typedef struct _STORNVME_PARAMETERS_DATA {
    BOOLEAN OptimizeBusyTiming;         // Оптимизировать busy timing
    BOOLEAN OptimizeTimeouts;           // Оптимизировать таймауты
    ULONG BusyPauseTimeInMs;           // Время паузы busy
    ULONG IoTimeoutValue;              // Значение IO таймаута
    ULONG IoLatencyCap;                // Лимит задержки IO
} STORNVME_PARAMETERS_DATA, *PSTORNVME_PARAMETERS_DATA;

// Структура для оптимизации параметров NVMe устройства
typedef struct _NVME_DEVICE_PARAMETERS_DATA {
    BOOLEAN OptimizeQueueDepth;         // Оптимизировать глубину очереди
    BOOLEAN DisableInterruptCoalescing; // Отключить interrupt coalescing
    BOOLEAN DisablePolling;             // Отключить polling
    ULONG IoQueueDepth;                // Глубина IO очереди
    ULONG IoSubmissionQueueCount;      // Количество submission очередей
    ULONG IoCompletionQueueCount;      // Количество completion очередей
    ULONG MaxTransferSize;             // Максимальный размер передачи
    ULONG HostMemoryBufferBytes;       // Размер Host Memory Buffer
} NVME_DEVICE_PARAMETERS_DATA, *PNVME_DEVICE_PARAMETERS_DATA;

// Структура для оптимизации параметров диска
typedef struct _DISK_PARAMETERS_DATA {
    BOOLEAN OptimizeBusyTiming;         // Оптимизировать busy timing
    BOOLEAN DisableIdlePowerManagement; // Отключить idle power management
    BOOLEAN DisableLogoETW;             // Отключить Logo ETW
    ULONG BusyPauseTime;               // Время паузы busy
    ULONG BusyRetryCount;              // Количество повторных попыток
    ULONG MinimumIdleTimeoutInMS;      // Минимальный idle timeout
} DISK_PARAMETERS_DATA, *PDISK_PARAMETERS_DATA;

#ifdef __cplusplus
extern "C" {
#endif

// Основная функция для применения всех StorPort оптимизаций
__declspec(dllexport) bool ApplyAllStorPortOptimizations();

// Индивидуальные функции StorPort оптимизации
__declspec(dllexport) bool OptimizeStorPortGlobalReal();
__declspec(dllexport) bool OptimizeStorNVMeParametersReal();
__declspec(dllexport) bool OptimizeNVMeDeviceParametersReal();
__declspec(dllexport) bool OptimizeDiskParametersReal();

#ifdef __cplusplus
}
#endif
