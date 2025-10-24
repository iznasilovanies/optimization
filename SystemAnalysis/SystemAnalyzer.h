#pragma once

#include <windows.h>
#include <string>
#include <vector>

// Структуры для анализа системы
typedef struct _SYSTEM_INFO_EXTENDED {
    SYSTEM_INFO basicInfo;
    DWORD processorCount;
    DWORD logicalProcessorCount;
    DWORD physicalProcessorCount;
    DWORD processorArchitecture;
    DWORD processorLevel;
    DWORD processorRevision;
    std::wstring processorBrandString;
    DWORD memoryMB;
    DWORD memoryGB;
    std::wstring computerName;
    std::wstring userName;
    BOOL isAMD;
    BOOL isIntel;
    BOOL isNVidia;
    BOOL isAMD_GPU;
    BOOL isHighEndSystem;
    BOOL isGamingSystem;
    DWORD recommendedThreadPriority;
    DWORD recommendedAffinityMask;
    DWORD recommendedQuantumUnit;
    DWORD recommendedCCDCount;
    DWORD recommendedReservedCores;
    BOOL recommendedDisableIdle;
    DWORD recommendedInterruptAffinity;
    DWORD recommendedDPCAffinity;
    DWORD recommendedMMCSSPriority;
    DWORD recommendedAudioPriority;
    DWORD recommendedUSBOptimization;
    DWORD recommendedNetworkOptimization;
    DWORD recommendedGPUOptimization;
    DWORD recommendedDiskOptimization;
} SYSTEM_INFO_EXTENDED, *PSYSTEM_INFO_EXTENDED;

typedef struct _OPTIMIZATION_PROFILE {
    std::wstring profileName;
    DWORD threadPriority;
    DWORD affinityMask;
    DWORD quantumUnit;
    DWORD ccdCount;
    DWORD reservedCores;
    BOOL disableIdle;
    DWORD interruptAffinity;
    DWORD dpcAffinity;
    DWORD mmcssPriority;
    DWORD audioPriority;
    DWORD usbOptimization;
    DWORD networkOptimization;
    DWORD gpuOptimization;
    DWORD diskOptimization;
    BOOL enableKernelOptimizations;
    BOOL enableStealthMode;
} OPTIMIZATION_PROFILE, *POPTIMIZATION_PROFILE;

// Профили оптимизации
#define PROFILE_GAMING "Gaming"
#define PROFILE_PERFORMANCE "Performance"
#define PROFILE_BALANCED "Balanced"
#define PROFILE_POWER_SAVER "Power Saver"
#define PROFILE_CUSTOM "Custom"

class SystemAnalyzer {
public:
    // Основные функции анализа
    static SYSTEM_INFO_EXTENDED AnalyzeSystem();
    static OPTIMIZATION_PROFILE GetOptimalProfile(const SYSTEM_INFO_EXTENDED& systemInfo);
    static OPTIMIZATION_PROFILE CreateCustomProfile(const SYSTEM_INFO_EXTENDED& systemInfo);
    
    // Функции определения железа
    static std::wstring GetProcessorBrandString();
    static DWORD GetLogicalProcessorCount();
    static DWORD GetPhysicalProcessorCount();
    static DWORD GetTotalMemoryMB();
    static BOOL IsAMDProcessor();
    static BOOL IsIntelProcessor();
    static BOOL IsNVidiaGPU();
    static BOOL IsAMDGPU();
    
    // Функции определения оптимальных значений
    static DWORD CalculateOptimalThreadPriority(DWORD processorCount, DWORD memoryGB);
    static DWORD CalculateOptimalAffinityMask(DWORD processorCount, BOOL isAMD);
    static DWORD CalculateOptimalQuantumUnit(DWORD processorCount);
    static DWORD CalculateOptimalCCDCount(DWORD processorCount, BOOL isAMD);
    static DWORD CalculateOptimalReservedCores(DWORD processorCount, BOOL isAMD);
    static BOOL ShouldDisableIdle(DWORD processorCount, BOOL isGamingSystem);
    static DWORD CalculateOptimalInterruptAffinity(DWORD processorCount);
    static DWORD CalculateOptimalDPCAffinity(DWORD processorCount);
    static DWORD CalculateOptimalMMCSSPriority(BOOL isGamingSystem);
    static DWORD CalculateOptimalAudioPriority(BOOL isGamingSystem);
    static DWORD CalculateOptimalUSBOptimization(BOOL isGamingSystem);
    static DWORD CalculateOptimalNetworkOptimization(BOOL isGamingSystem);
    static DWORD CalculateOptimalGPUOptimization(BOOL isGamingSystem);
    static DWORD CalculateOptimalDiskOptimization(BOOL isGamingSystem);
    
    // Функции проверки и валидации
    static BOOL ValidateOptimizationProfile(const OPTIMIZATION_PROFILE& profile);
    static BOOL TestOptimizationValues(const OPTIMIZATION_PROFILE& profile);
    static BOOL IsSystemStableAfterOptimization(const OPTIMIZATION_PROFILE& profile);
    
    // Функции сохранения и загрузки профилей
    static BOOL SaveProfileToRegistry(const OPTIMIZATION_PROFILE& profile, const std::wstring& profileName);
    static OPTIMIZATION_PROFILE LoadProfileFromRegistry(const std::wstring& profileName);
    static std::vector<std::wstring> GetAvailableProfiles();
    
    // Функции логирования
    static void LogSystemAnalysis(const SYSTEM_INFO_EXTENDED& systemInfo);
    static void LogOptimizationProfile(const OPTIMIZATION_PROFILE& profile);
    static void LogOptimizationResults(const OPTIMIZATION_PROFILE& profile, BOOL success);
};



