#pragma once

// DXGKRNL Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на исследованиях DXGKRNL.SYS параметров через WPA/WPR, IDA, WinDbg

#include <ntddk.h>

// IOCTL коды для оптимизации DXGKRNL параметров
#define IOCTL_SET_HAGS_MODE CTL_CODE(FILE_DEVICE_UNKNOWN, 0xB00, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_TDR_PARAMETERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xB01, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GRAPHICS_SCHEDULER CTL_CODE(FILE_DEVICE_UNKNOWN, 0xB02, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_OVERLAY_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xB03, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_DISPLAY_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xB04, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GPU_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0xB05, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для оптимизации DXGKRNL параметров

// Структура для настройки HAGS (Hardware Accelerated GPU Scheduling)
typedef struct _HAGS_MODE_DATA {
    ULONG HwSchMode;                    // Режим HAGS (def 2)
    BOOLEAN OverrideBlockList;          // HwSchOverrideBlockList (def 1)
    BOOLEAN TreatExperimentalAsStable;  // HwSchTreatExperimentalAsStable (def 0)
} HAGS_MODE_DATA, *PHAGS_MODE_DATA;

// Структура для настройки TDR (Timeout Detection and Recovery) параметров
typedef struct _TDR_PARAMETERS_DATA {
    ULONG TdrDelay;         // TdrDelay (def 2)
    ULONG TdrDdiDelay;      // TdrDdiDelay (def 5)
    ULONG TdrDebugMode;     // TdrDebugMode (def 2)
    ULONG TdrLevel;         // TdrLevel (def 3)
    ULONG TdrLimitCount;    // TdrLimitCount (def 5)
    ULONG TdrLimitTime;     // TdrLimitTime (def 60 секунд в hex)
} TDR_PARAMETERS_DATA, *PTDR_PARAMETERS_DATA;

// Структура для оптимизации графического планировщика
typedef struct _GRAPHICS_SCHEDULER_DATA {
    ULONG QuantumUnit;                      // QuantumUnit (def 25000)
    ULONG PreemptionQuantumUnit;            // PreemptionQuantumUnit (def 50000)
    ULONG MaxYieldInterval;                 // MaxYieldInterval (def 16)
    ULONG MinYieldInterval;                 // MinYieldInterval (def 8000)
    ULONG MaximumAllowedPreemptionDelay;    // MaximumAllowedPreemptionDelay (def 900)
    ULONG ForegroundPriorityBoost;          // ForegroundPriorityBoost (def 1)
    ULONG AudioDgAutoBoostPriority;         // AudioDgAutoBoostPriority (def 24)
} GRAPHICS_SCHEDULER_DATA, *PGRAPHICS_SCHEDULER_DATA;

// Структура для настройки оверлеев
typedef struct _OVERLAY_SETTINGS_DATA {
    BOOLEAN DisableOverlays;        // DisableOverlays (def 0) - критично для FSO!
    BOOLEAN ForceDirectFlip;        // ForceDirectFlip (def 0)
    BOOLEAN ForceSecondaryMPOSupport; // ForceSecondaryMPOSupport (def 0)
} OVERLAY_SETTINGS_DATA, *POVERLAY_SETTINGS_DATA;

// Структура для настройки дисплея
typedef struct _DISPLAY_SETTINGS_DATA {
    ULONG MultiMonSupport;              // MultiMonSupport (def 1)
    ULONG DisableIndependentVidPnVSync; // DisableIndependentVidPnVSync (def 0)
    BOOLEAN ForceVariableRefresh;       // ForceVariableRefresh (def 0)
} DISPLAY_SETTINGS_DATA, *PDISPLAY_SETTINGS_DATA;

// Структура для оптимизации GPU памяти
typedef struct _GPU_MEMORY_DATA {
    ULONG LeanMemoryLimit;              // LeanMemoryLimit (def 1395864371)
    ULONG TerminationListSizeLimit;     // TerminationListSizeLimit (def 04000000)
    BOOLEAN DisableVaBackedVm;          // DisableVaBackedVm (def 0)
} GPU_MEMORY_DATA, *PGPU_MEMORY_DATA;

// Объявления реальных кернел функций - БЕЗ ЗАГЛУШЕК!
NTSTATUS SetHAGSModeKernel(PHAGS_MODE_DATA data);
NTSTATUS SetTDRParametersKernel(PTDR_PARAMETERS_DATA data);
NTSTATUS OptimizeGraphicsSchedulerKernel(PGRAPHICS_SCHEDULER_DATA data);
NTSTATUS SetOverlaySettingsKernel(POVERLAY_SETTINGS_DATA data);
NTSTATUS SetDisplaySettingsKernel(PDISPLAY_SETTINGS_DATA data);
NTSTATUS OptimizeGPUMemoryKernel(PGPU_MEMORY_DATA data);
