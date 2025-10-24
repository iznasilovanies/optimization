#pragma once

// Hetero Scheduler Driver Header - РЕАЛЬНЫЕ ФУНКЦИИ БЕЗ ЗАГЛУШЕК!
// Основано на исследованиях гетерогенного планирования и SmallProcessorMask

#include <windows.h>

// IOCTL коды для управления гетерогенным планированием
#define IOCTL_SET_SMALL_PROCESSOR_MASK CTL_CODE(FILE_DEVICE_UNKNOWN, 0xC00, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_HETERO_POLICY CTL_CODE(FILE_DEVICE_UNKNOWN, 0xC01, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_DYNAMIC_HETERO_PARAMETERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0xC02, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_HETERO_SCHEDULING CTL_CODE(FILE_DEVICE_UNKNOWN, 0xC03, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_FAVORED_CORE_POLICY CTL_CODE(FILE_DEVICE_UNKNOWN, 0xC04, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_CCD_POLICY CTL_CODE(FILE_DEVICE_UNKNOWN, 0xC05, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для управления гетерогенным планированием

// Структура для настройки SmallProcessorMask
typedef struct _SMALL_PROCESSOR_MASK_DATA {
    ULONG GroupId;              // ID группы процессоров (00, 01, etc.)
    ULONG SmallProcessorMask;   // Маска маленьких процессоров (битовая маска)
} SMALL_PROCESSOR_MASK_DATA, *PSMALL_PROCESSOR_MASK_DATA;

// Структура для настройки гетерогенной политики
typedef struct _HETERO_POLICY_DATA {
    ULONG BootHeteroPolicyOverride;        // BootHeteroPolicyOverride (def 0)
    ULONG HeteroMultiCoreClassesEnabled;   // HeteroMultiCoreClassesEnabled (def ffffffff)
    ULONG HeteroMultiClassParkingEnabled;  // HeteroMultiClassParkingEnabled (def ffffffff)
} HETERO_POLICY_DATA, *PHETERO_POLICY_DATA;

// Структура для настройки динамических параметров гетерогенного планирования
typedef struct _DYNAMIC_HETERO_DATA {
    ULONG DefaultDynamicHeteroCpuPolicy;           // DefaultDynamicHeteroCpuPolicy (def 3)
    ULONG DynamicHeteroCpuPolicyMask;              // DynamicHeteroCpuPolicyMask (def 7)
    ULONG DynamicHeteroCpuPolicyImportant;         // DynamicHeteroCpuPolicyImportant (def 2)
    ULONG DynamicHeteroCpuPolicyImportantShort;    // DynamicHeteroCpuPolicyImportantShort (def 3)
    ULONG DynamicHeteroCpuPolicyImportantPriority; // DynamicHeteroCpuPolicyImportantPriority (def 8)
    ULONG DynamicHeteroCpuPolicyExpectedRuntime;   // DynamicHeteroCpuPolicyExpectedRuntime (def 5200 ms)
} DYNAMIC_HETERO_DATA, *PDYNAMIC_HETERO_DATA;

// Структура для оптимизации гетерогенного планирования
typedef struct _HETERO_SCHEDULING_DATA {
    ULONG HeteroSchedulerOptions;      // HeteroSchedulerOptions (def 0)
    ULONG HeteroSchedulerOptionsMask;  // HeteroSchedulerOptionsMask (def 0)
    ULONG CacheAwareScheduling;        // CacheAwareScheduling (def 2f)
} HETERO_SCHEDULING_DATA, *PHETERO_SCHEDULING_DATA;

// Структура для политики предпочитаемых ядер
typedef struct _FAVORED_CORE_DATA {
    ULONG HeteroFavoredCoreFallback;   // HeteroFavoredCoreFallback (def 0)
    ULONG VirtualHeteroHysteresis;     // VirtualHeteroHysteresis (def ffffffff)
} FAVORED_CORE_DATA, *PFAVORED_CORE_DATA;

// Структура для оптимизации CCD политики (AMD Ryzen)
typedef struct _CCD_POLICY_DATA {
    ULONG RebalanceMinPriority;        // RebalanceMinPriority (def 1)
    ULONG IdealNodeRandomized;         // IdealNodeRandomized (def 1)
    ULONG ForceParkingRequested;       // ForceParkingRequested (def 1)
} CCD_POLICY_DATA, *PCCD_POLICY_DATA;

#ifdef __cplusplus
extern "C" {
#endif

// Основные функции управления гетерогенным планированием
__declspec(dllexport) bool ApplyAllHeteroSchedulerOptimizations();

// Индивидуальные функции управления гетерогенным планированием
__declspec(dllexport) bool SetSmallProcessorMaskReal(ULONG groupId, ULONG smallProcessorMask);
__declspec(dllexport) bool SetHeteroPolicyReal();
__declspec(dllexport) bool SetDynamicHeteroParametersReal();
__declspec(dllexport) bool OptimizeHeteroSchedulingReal();
__declspec(dllexport) bool SetFavoredCorePolicyReal();
__declspec(dllexport) bool OptimizeCCDPolicyReal();

#ifdef __cplusplus
}
#endif
