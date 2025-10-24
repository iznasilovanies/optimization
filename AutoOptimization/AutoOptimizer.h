#pragma once

#include "../SystemAnalysis/SystemAnalyzer.h"
#include "../GameProfiles/GameProfileManager.h"
#include "../GameProfiles/AdvancedGameOptimization.h"
#include <windows.h>
#include <string>

class AutoOptimizer {
public:
    // Основные функции автооптимизации
    static BOOL PerformAutoOptimization();
    static BOOL AnalyzeAndOptimize();
    static BOOL ApplyOptimalProfile(const OPTIMIZATION_PROFILE& profile);
    
    // Функции для работы с профилями
    static OPTIMIZATION_PROFILE GetBestProfileForSystem();
    static BOOL SaveCurrentProfile(const std::wstring& profileName);
    static BOOL LoadProfile(const std::wstring& profileName);
    
    // Функции для проверки и валидации
    static BOOL ValidateSystemBeforeOptimization();
    static BOOL TestOptimizationStability();
    static BOOL RollbackOptimization();
    
    // Функции для логирования и отчетов
    static void LogOptimizationProcess();
    static void GenerateOptimizationReport();
    static void ShowOptimizationResults();
};
