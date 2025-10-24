#pragma once

#include <windows.h>
#include <string>
#include <vector>

// Структура для продвинутой оптимизации игр
typedef struct _ADVANCED_GAME_OPTIMIZATION {
    // AUTOBOOST Management
    BOOL enableAutoBoostManagement;
    BOOL detectAutoBoost;
    BOOL resetAutoBoost;
    BOOL preventPriorityInversion;
    BOOL fixNVIDIA24H2Issue;
    
    // Advanced Thread Management
    BOOL enableSMTManagement;
    BOOL optimizeContextSwitching;
    BOOL preventCachePollution;
    BOOL controlThreadMigration;
    
    // Advanced Memory Management
    BOOL optimizeMemoryBandwidth;
    BOOL reduceMemoryLatency;
    BOOL optimizeMemoryPrefetching;
    
    // Advanced GPU Management
    BOOL controlGPUBoost;
    BOOL manageGPUPower;
    BOOL manageGPUTemperature;
    
    // Advanced System Management
    BOOL optimizeSystemThreads;
    BOOL manageCSRSSThreads;
    BOOL manageDWMThreads;
    
    // Advanced Monitoring
    BOOL enablePerformanceMonitoring;
    BOOL enableBottleneckDetection;
    BOOL enableRealTimeOptimization;
    
    // Specific optimizations
    DWORD targetFPS;
    DWORD maxLatency; // microseconds
    BOOL enableLowLatencyMode;
    BOOL enableReflexMode;
    BOOL enableAntiLagMode;
} ADVANCED_GAME_OPTIMIZATION, *PADVANCED_GAME_OPTIMIZATION;

class AdvancedGameOptimization {
public:
    // AUTOBOOST Management
    static BOOL DetectAutoBoost();
    static BOOL ResetAutoBoost();
    static BOOL PreventPriorityInversion();
    static BOOL FixNVIDIA24H2Issue();
    static BOOL ManageAutoBoost(const ADVANCED_GAME_OPTIMIZATION& config);
    
    // Advanced Thread Management
    static BOOL ManageSMTSets();
    static BOOL OptimizeContextSwitching();
    static BOOL PreventCachePollution();
    static BOOL ControlThreadMigration();
    static BOOL OptimizeThreadManagement(const ADVANCED_GAME_OPTIMIZATION& config);
    
    // Advanced Memory Management
    static BOOL OptimizeMemoryBandwidth();
    static BOOL ReduceMemoryLatency();
    static BOOL OptimizeMemoryPrefetching();
    static BOOL OptimizeMemoryManagement(const ADVANCED_GAME_OPTIMIZATION& config);
    
    // Advanced GPU Management
    static BOOL ControlGPUBoost();
    static BOOL ManageGPUPower();
    static BOOL ManageGPUTemperature();
    static BOOL OptimizeGPUManagement(const ADVANCED_GAME_OPTIMIZATION& config);
    
    // Advanced System Management
    static BOOL OptimizeSystemThreads();
    static BOOL ManageCSRSSThreads();
    static BOOL ManageDWMThreads();
    static BOOL OptimizeSystemManagement(const ADVANCED_GAME_OPTIMIZATION& config);
    
    // Advanced Monitoring
    static BOOL MonitorPerformance();
    static BOOL DetectBottlenecks();
    static BOOL OptimizeRealTime();
    static BOOL EnableAdvancedMonitoring(const ADVANCED_GAME_OPTIMIZATION& config);
    
    // Main optimization function
    static BOOL ApplyAdvancedOptimization(const ADVANCED_GAME_OPTIMIZATION& config);
    static BOOL RestoreAdvancedOptimization();
    
    // Utility functions
    static BOOL IsNVIDIA24H2IssuePresent();
    static BOOL IsAutoBoostActive();
    static BOOL IsCachePollutionPresent();
    static BOOL IsMemoryBottleneckPresent();
    static BOOL IsGPUBottleneckPresent();
    
    // Logging functions
    static void LogAdvancedOptimization(const ADVANCED_GAME_OPTIMIZATION& config);
    static void LogOptimizationResults(BOOL success);
    static void LogBottleneckDetection();
    static void LogPerformanceMetrics();
};



