#pragma once

// Real System Optimizer Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на исследованиях L0W LΛTENCY GΛM1NG и реальных кернел оптимизациях

#include <windows.h>

// IOCTL коды для реальных кернел-уровневых оптимизаций
#define IOCTL_SET_WIN32_PRIORITY_SEPARATION CTL_CODE(FILE_DEVICE_UNKNOWN, 0x900, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_MMCSS_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x901, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_HAGS_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x902, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_FSO_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x903, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_USB_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x904, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_TIMERS_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x905, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_SYSTEM_TIMER_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x906, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_DWM_CSRSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x907, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_INPUT_SERVICES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x908, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_C_STATES_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x909, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_INTERRUPT_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x90A, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_DPC_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x90B, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_MSR_REGISTERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x90C, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для реальных оптимизаций
typedef struct _WIN32_PRIORITY_SEPARATION_DATA {
    ULONG Value; // 0x24 для оптимальной игровой производительности
} WIN32_PRIORITY_SEPARATION_DATA, *PWIN32_PRIORITY_SEPARATION_DATA;

typedef struct _MMCSS_OPTIMIZATION_DATA {
    ULONG64 AffinityMask; // Маска аффинити для игровых потоков
    ULONG Priority;       // Приоритет MMCSS
    ULONG QoSLevel;       // Уровень QoS
} MMCSS_OPTIMIZATION_DATA, *PMMCSS_OPTIMIZATION_DATA;

typedef struct _HAGS_OPTIMIZATION_DATA {
    BOOLEAN Enabled;      // Включить HAGS
    ULONG Mode;           // Режим HAGS
} HAGS_OPTIMIZATION_DATA, *PHAGS_OPTIMIZATION_DATA;

typedef struct _FSO_OPTIMIZATION_DATA {
    BOOLEAN Enabled;      // Включить Fullscreen Optimizations
    ULONG Mode;           // Режим FSO
} FSO_OPTIMIZATION_DATA, *PFSO_OPTIMIZATION_DATA;

typedef struct _USB_OPTIMIZATION_DATA {
    BOOLEAN IMODEnabled;  // Включить Interrupt Moderation
    BOOLEAN MSIEnabled;   // Включить MSI режим
    ULONG ControllerId;   // ID контроллера USB
} USB_OPTIMIZATION_DATA, *PUSB_OPTIMIZATION_DATA;

typedef struct _TIMER_OPTIMIZATION_DATA {
    ULONG TimerResolution;    // Разрешение таймера в микросекундах
    BOOLEAN HighPrecision;    // Высокая точность таймера
} TIMER_OPTIMIZATION_DATA, *PTIMER_OPTIMIZATION_DATA;

typedef struct _SYSTEM_TIMER_DATA {
    BOOLEAN HighFrequencyMode;    // Высокочастотный режим системного таймера
    ULONG InterruptFrequency;     // Частота прерываний таймера
} SYSTEM_TIMER_DATA, *PSYSTEM_TIMER_DATA;

typedef struct _DWM_CSRSS_DATA {
    BOOLEAN OptimizeDWM;      // Оптимизировать DWM потоки
    BOOLEAN OptimizeCSRSS;    // Оптимизировать CSRSS потоки
    ULONG64 AffinityMask;     // Маска аффинити
} DWM_CSRSS_DATA, *PDWM_CSRSS_DATA;

typedef struct _GAME_INPUT_DATA {
    BOOLEAN DisableGameInputService;  // Отключить GameInput сервис
    BOOLEAN OptimizeInputThreads;     // Оптимизировать потоки ввода
} GAME_INPUT_DATA, *PGAME_INPUT_DATA;

typedef struct _C_STATES_DATA {
    BOOLEAN DisableCStates;   // Отключить C-States
    ULONG MaxCState;          // Максимальный C-State
} C_STATES_DATA, *PC_STATES_DATA;

typedef struct _INTERRUPT_AFFINITY_DATA {
    ULONG64 AffinityMask;     // Маска аффинити для прерываний
    ULONG DeviceType;         // Тип устройства (USB, Network, etc.)
} INTERRUPT_AFFINITY_DATA, *PINTERRUPT_AFFINITY_DATA;

typedef struct _DPC_AFFINITY_DATA {
    ULONG64 AffinityMask;     // Маска аффинити для DPC
    ULONG Priority;           // Приоритет DPC
} DPC_AFFINITY_DATA, *PDPC_AFFINITY_DATA;

typedef struct _MSR_REGISTERS_DATA {
    BOOLEAN OptimizePowerManagement;  // Оптимизировать управление питанием
    BOOLEAN OptimizePerformance;      // Оптимизировать производительность
    ULONG MSRAddress;                 // Адрес MSR регистра
    ULONG64 MSRValue;                 // Значение MSR регистра
} MSR_REGISTERS_DATA, *PMSR_REGISTERS_DATA;

#ifdef __cplusplus
extern "C" {
#endif

// Основные функции реальных оптимизаций
__declspec(dllexport) bool ApplyAllRealOptimizations();

// Индивидуальные функции реальных оптимизаций
__declspec(dllexport) bool OptimizeWin32PrioritySeparationReal();
__declspec(dllexport) bool OptimizeMMCSSReal();
__declspec(dllexport) bool OptimizeHAGSReal();
__declspec(dllexport) bool OptimizeFSOReal();
__declspec(dllexport) bool OptimizeUSBControllersReal();
__declspec(dllexport) bool OptimizeTimersReal();
__declspec(dllexport) bool OptimizeSystemTimerInterruptsReal();
__declspec(dllexport) bool OptimizeDWMAndCSRSSReal();
__declspec(dllexport) bool OptimizeGameInputServicesReal();
__declspec(dllexport) bool OptimizeCStatesReal();
__declspec(dllexport) bool OptimizeInterruptAffinityReal();
__declspec(dllexport) bool OptimizeDPCAffinityReal();
__declspec(dllexport) bool OptimizeMSRRegistersReal();

#ifdef __cplusplus
}
#endif