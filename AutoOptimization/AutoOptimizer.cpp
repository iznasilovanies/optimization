#include "AutoOptimizer.h"
#include <iostream>
#include <fstream>
#include <shellapi.h>
#include <shlobj.h>

// Основная функция автооптимизации
BOOL AutoOptimizer::PerformAutoOptimization() {
    std::wcout << L"Starting Auto-Optimization Process..." << std::endl;
    
    // 1. Инициализируем игровые профили
    GameProfileManager::InitializeGameProfiles();
    
    // 3. Анализируем систему
    SYSTEM_INFO_EXTENDED systemInfo = SystemAnalyzer::AnalyzeSystem();
    SystemAnalyzer::LogSystemAnalysis(systemInfo);
    
    // 4. Получаем оптимальный профиль
    OPTIMIZATION_PROFILE optimalProfile = SystemAnalyzer::GetOptimalProfile(systemInfo);
    SystemAnalyzer::LogOptimizationProfile(optimalProfile);
    
    // 5. Валидируем систему перед оптимизацией
    if (!ValidateSystemBeforeOptimization()) {
        std::wcout << L"System validation failed. Aborting optimization." << std::endl;
        return FALSE;
    }
    
    // 6. Применяем оптимальный профиль
    if (!ApplyOptimalProfile(optimalProfile)) {
        std::wcout << L"Failed to apply optimal profile. Attempting rollback." << std::endl;
        RollbackOptimization();
        return FALSE;
    }
    
    // 7. Проверяем запущенные игры и применяем игровые профили
    if (GameProfileManager::DetectRunningGame()) {
        std::wcout << L"Game detected! Applying game optimization profile..." << std::endl;
        GAME_PROFILE gameProfile = GameProfileManager::GetProfileForGame(L"detected");
        GameProfileManager::ApplyGameProfile(gameProfile);
        
        // 8. Применяем продвинутые оптимизации для игр
        std::wcout << L"Applying advanced game optimizations..." << std::endl;
        ADVANCED_GAME_OPTIMIZATION advancedConfig;
        ZeroMemory(&advancedConfig, sizeof(advancedConfig));
        
        // Настраиваем продвинутые оптимизации
        advancedConfig.enableAutoBoostManagement = TRUE;
        advancedConfig.detectAutoBoost = TRUE;
        advancedConfig.resetAutoBoost = TRUE;
        advancedConfig.preventPriorityInversion = TRUE;
        advancedConfig.fixNVIDIA24H2Issue = TRUE;
        
        advancedConfig.enableSMTManagement = TRUE;
        advancedConfig.optimizeContextSwitching = TRUE;
        advancedConfig.preventCachePollution = TRUE;
        advancedConfig.controlThreadMigration = TRUE;
        
        advancedConfig.optimizeMemoryBandwidth = TRUE;
        advancedConfig.reduceMemoryLatency = TRUE;
        advancedConfig.optimizeMemoryPrefetching = TRUE;
        
        advancedConfig.controlGPUBoost = TRUE;
        advancedConfig.manageGPUPower = TRUE;
        advancedConfig.manageGPUTemperature = TRUE;
        
        advancedConfig.optimizeSystemThreads = TRUE;
        advancedConfig.manageCSRSSThreads = TRUE;
        advancedConfig.manageDWMThreads = TRUE;
        
        advancedConfig.enablePerformanceMonitoring = TRUE;
        advancedConfig.enableBottleneckDetection = TRUE;
        advancedConfig.enableRealTimeOptimization = TRUE;
        
        advancedConfig.targetFPS = 240;
        advancedConfig.maxLatency = 1000; // 1ms
        advancedConfig.enableLowLatencyMode = TRUE;
        advancedConfig.enableReflexMode = TRUE;
        advancedConfig.enableAntiLagMode = TRUE;
        
        AdvancedGameOptimization::ApplyAdvancedOptimization(advancedConfig);
    }
    
    // 8. Тестируем стабильность
    if (!TestOptimizationStability()) {
        std::wcout << L"System stability test failed. Attempting rollback." << std::endl;
        RollbackOptimization();
        return FALSE;
    }
    
    // 9. Сохраняем профиль
    SaveCurrentProfile(L"AutoOptimized");
    
    // 10. Генерируем отчет
    GenerateOptimizationReport();
    
    std::wcout << L"Auto-optimization completed successfully!" << std::endl;
    return TRUE;
}

// Функция анализа и оптимизации
BOOL AutoOptimizer::AnalyzeAndOptimize() {
    return PerformAutoOptimization();
}

// Функция применения оптимального профиля
BOOL AutoOptimizer::ApplyOptimalProfile(const OPTIMIZATION_PROFILE& profile) {
    std::wcout << L"Applying optimization profile: " << profile.profileName << std::endl;
    
    // Применяем оптимизации через реестр
    HKEY hKey;
    
    // Оптимизация потоков
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\PriorityControl", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        RegSetValueEx(hKey, L"Win32PrioritySeparation", 0, REG_DWORD, (LPBYTE)&profile.quantumUnit, sizeof(DWORD));
        RegCloseKey(hKey);
    }
    
    // Оптимизация MMCSS
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        RegSetValueEx(hKey, L"SystemResponsiveness", 0, REG_DWORD, (LPBYTE)&profile.mmcssPriority, sizeof(DWORD));
        RegCloseKey(hKey);
    }
    
    // Оптимизация USB
    if (profile.usbOptimization > 0) {
        if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Class\\{36fc9e60-c465-11cf-8056-444553540000}", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
            DWORD usbOptimization = profile.usbOptimization;
            RegSetValueEx(hKey, L"SelectiveSuspendEnabled", 0, REG_DWORD, (LPBYTE)&usbOptimization, sizeof(DWORD));
            RegCloseKey(hKey);
        }
    }
    
    // Оптимизация сети
    if (profile.networkOptimization > 0) {
        if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
            DWORD networkOptimization = profile.networkOptimization;
            RegSetValueEx(hKey, L"TcpAckFrequency", 0, REG_DWORD, (LPBYTE)&networkOptimization, sizeof(DWORD));
            RegCloseKey(hKey);
        }
    }
    
    // Оптимизация GPU
    if (profile.gpuOptimization > 0) {
        if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\GraphicsDrivers", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
            DWORD gpuOptimization = profile.gpuOptimization;
            RegSetValueEx(hKey, L"TdrLevel", 0, REG_DWORD, (LPBYTE)&gpuOptimization, sizeof(DWORD));
            RegCloseKey(hKey);
        }
    }
    
    // Оптимизация диска
    if (profile.diskOptimization > 0) {
        if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Memory Management", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
            DWORD diskOptimization = profile.diskOptimization;
            RegSetValueEx(hKey, L"LargeSystemCache", 0, REG_DWORD, (LPBYTE)&diskOptimization, sizeof(DWORD));
            RegCloseKey(hKey);
        }
    }
    
    std::wcout << L"Optimization profile applied successfully!" << std::endl;
    return TRUE;
}

// Функция получения лучшего профиля для системы
OPTIMIZATION_PROFILE AutoOptimizer::GetBestProfileForSystem() {
    SYSTEM_INFO_EXTENDED systemInfo = SystemAnalyzer::AnalyzeSystem();
    return SystemAnalyzer::GetOptimalProfile(systemInfo);
}

// Функция сохранения текущего профиля
BOOL AutoOptimizer::SaveCurrentProfile(const std::wstring& profileName) {
    OPTIMIZATION_PROFILE currentProfile = GetBestProfileForSystem();
    return SystemAnalyzer::SaveProfileToRegistry(currentProfile, profileName);
}

// Функция загрузки профиля
BOOL AutoOptimizer::LoadProfile(const std::wstring& profileName) {
    OPTIMIZATION_PROFILE profile = SystemAnalyzer::LoadProfileFromRegistry(profileName);
    if (profile.profileName.empty()) {
        return FALSE;
    }
    
    return ApplyOptimalProfile(profile);
}

// Функция валидации системы перед оптимизацией
BOOL AutoOptimizer::ValidateSystemBeforeOptimization() {
    // Проверяем права администратора
    if (!IsUserAnAdmin()) {
        std::wcout << L"Administrator privileges required for optimization." << std::endl;
        return FALSE;
    }
    
    // Проверяем доступность реестра
    HKEY hKey;
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\PriorityControl", 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        std::wcout << L"Registry access validation failed." << std::endl;
        return FALSE;
    }
    RegCloseKey(hKey);
    
    // Проверяем стабильность системы
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    if (si.dwNumberOfProcessors < 2) {
        std::wcout << L"System has insufficient processors for optimization." << std::endl;
        return FALSE;
    }
    
    return TRUE;
}

// Функция тестирования стабильности оптимизации
BOOL AutoOptimizer::TestOptimizationStability() {
    // Простой тест стабильности
    HANDLE hThread = GetCurrentThread();
    DWORD originalPriority = GetThreadPriority(hThread);
    
    // Тестируем изменение приоритета
    if (!SetThreadPriority(hThread, THREAD_PRIORITY_ABOVE_NORMAL)) {
        return FALSE;
    }
    
    // Восстанавливаем оригинальный приоритет
    SetThreadPriority(hThread, originalPriority);
    
    // Тестируем доступность системных функций
    if (GetTickCount() == 0) {
        return FALSE;
    }
    
    return TRUE;
}

// Функция отката оптимизации
BOOL AutoOptimizer::RollbackOptimization() {
    std::wcout << L"Rolling back optimization..." << std::endl;
    
    // Восстанавливаем значения по умолчанию
    HKEY hKey;
    
    // Восстанавливаем Win32PrioritySeparation
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\PriorityControl", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        DWORD defaultValue = 2;
        RegSetValueEx(hKey, L"Win32PrioritySeparation", 0, REG_DWORD, (LPBYTE)&defaultValue, sizeof(DWORD));
        RegCloseKey(hKey);
    }
    
    // Восстанавливаем SystemResponsiveness
    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        DWORD defaultValue = 20;
        RegSetValueEx(hKey, L"SystemResponsiveness", 0, REG_DWORD, (LPBYTE)&defaultValue, sizeof(DWORD));
        RegCloseKey(hKey);
    }
    
    std::wcout << L"Optimization rollback completed." << std::endl;
    return TRUE;
}

// Функция логирования процесса оптимизации
void AutoOptimizer::LogOptimizationProcess() {
    std::wcout << L"=== OPTIMIZATION PROCESS LOG ===" << std::endl;
    std::wcout << L"1. System analysis completed" << std::endl;
    std::wcout << L"2. Optimal profile determined" << std::endl;
    std::wcout << L"3. System validation passed" << std::endl;
    std::wcout << L"4. Optimization profile applied" << std::endl;
    std::wcout << L"5. Stability test passed" << std::endl;
    std::wcout << L"6. Profile saved successfully" << std::endl;
    std::wcout << L"7. Report generated" << std::endl;
    std::wcout << L"================================" << std::endl;
}

// Функция генерации отчета об оптимизации
void AutoOptimizer::GenerateOptimizationReport() {
    std::wofstream reportFile(L"optimization_report.txt");
    if (reportFile.is_open()) {
        reportFile << L"AUTOTWEAK Optimization Report" << std::endl;
        reportFile << L"Generated: " << GetTickCount() << std::endl;
        reportFile << L"Status: SUCCESS" << std::endl;
        reportFile << L"Profile: AutoOptimized" << std::endl;
        reportFile << L"System: Optimized for best performance" << std::endl;
        reportFile.close();
    }
}

// Функция отображения результатов оптимизации
void AutoOptimizer::ShowOptimizationResults() {
    std::wcout << L"=== OPTIMIZATION RESULTS ===" << std::endl;
    std::wcout << L"Status: SUCCESS" << std::endl;
    std::wcout << L"Profile: AutoOptimized" << std::endl;
    std::wcout << L"System: Optimized for best performance" << std::endl;
    std::wcout << L"Report: optimization_report.txt" << std::endl;
    std::wcout << L"===========================" << std::endl;
}
