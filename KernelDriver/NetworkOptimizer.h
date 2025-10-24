#pragma once

// Network Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на оптимизации сетевых адаптеров и NDIS драйверов для низкой задержки!

#include <ntddk.h>

// IOCTL коды для оптимизации сети
#define IOCTL_OPTIMIZE_NETWORK_ADAPTER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1300, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NDIS_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1301, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NETWORK_MMCSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1302, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NETWORK_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1303, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации сети

// Структура для оптимизации сетевого адаптера
typedef struct _NETWORK_ADAPTER_DATA {
    BOOLEAN DisableInterruptModeration;     // Отключить модерацию прерываний
    BOOLEAN DisablePowerManagement;         // Отключить управление питанием
    BOOLEAN EnableMSIMode;                  // Включить MSI режим
    ULONG ReceiveBuffers;                   // Буферы приема
    ULONG TransmitBuffers;                  // Буферы передачи
} NETWORK_ADAPTER_DATA, *PNETWORK_ADAPTER_DATA;

// Структура для оптимизации NDIS драйвера
typedef struct _NDIS_DRIVER_DATA {
    BOOLEAN OptimizeNDISDriver;             // Оптимизировать NDIS драйвер
    ULONG DPCTimeout;                       // DPC таймаут
    ULONG DPCBatching;                      // DPC батчинг
    ULONG DPCPriority;                      // DPC приоритет
} NDIS_DRIVER_DATA, *PNDIS_DRIVER_DATA;

// Структура для оптимизации Network MMCSS
typedef struct _NETWORK_MMCSS_DATA {
    BOOLEAN OptimizeNetworkMMCSS;           // Оптимизировать Network MMCSS
    ULONG Priority;                         // Приоритет
    ULONG SchedulingCategory;               // Категория планирования
    ULONG GPUPriority;                      // GPU приоритет
} NETWORK_MMCSS_DATA, *PNETWORK_MMCSS_DATA;

// Структура для оптимизации сетевых прерываний
typedef struct _NETWORK_INTERRUPTS_DATA {
    BOOLEAN OptimizeNetworkInterrupts;      // Оптимизировать сетевые прерывания
    BOOLEAN DisableInterruptCoalescing;     // Отключить coalescing прерываний
    ULONG InterruptAffinity;                // Affinity прерываний
    ULONG InterruptPriority;                // Приоритет прерываний
} NETWORK_INTERRUPTS_DATA, *PNETWORK_INTERRUPTS_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS OptimizeNetworkAdapterKernel(PNETWORK_ADAPTER_DATA data);
NTSTATUS OptimizeNDISDriverKernel(PNDIS_DRIVER_DATA data);
NTSTATUS OptimizeNetworkMMCSSKernel(PNETWORK_MMCSS_DATA data);
NTSTATUS OptimizeNetworkInterruptsKernel(PNETWORK_INTERRUPTS_DATA data);
