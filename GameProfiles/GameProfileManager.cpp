#include "GameProfileManager.h"
#include <iostream>
#include <fstream>
#include <tlhelp32.h>
#include <psapi.h>
#include <algorithm>

// Глобальные переменные
static GAME_PROFILE g_currentProfile;
static BOOL g_gameOptimizationActive = FALSE;
static std::vector<std::wstring> g_disabledServices;
static std::vector<DWORD> g_optimizedProcesses;
static DWORD g_originalMMCSSPriority = 20;
static BOOL g_originalIdleState = TRUE;

// Инициализация профилей игр
BOOL GameProfileManager::InitializeGameProfiles() {
    std::wcout << L"Initializing game profiles..." << std::endl;
    
    // Здесь можно загрузить профили из файла или создать предустановленные
    return TRUE;
}

// Обнаружение запущенной игры
BOOL GameProfileManager::DetectRunningGame() {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return FALSE;
    }
    
    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32W);
    
    // Список игр для обнаружения
    std::vector<std::wstring> gameProcesses = {
        L"cs2.exe", L"valorant.exe", L"r5apex.exe", L"fortnite.exe",
        L"cod.exe", L"overwatch.exe", L"league of legends.exe", L"dota2.exe",
        L"rust.exe", L"escapefromtarkov.exe"
    };
    
    if (Process32FirstW(hSnapshot, &pe32)) {
        do {
            std::wstring processName = pe32.szExeFile;
            std::transform(processName.begin(), processName.end(), processName.begin(), ::tolower);
            
            for (const auto& gameProcess : gameProcesses) {
                if (processName.find(gameProcess) != std::wstring::npos) {
                    LogGameDetection(gameProcess);
                    CloseHandle(hSnapshot);
                    return TRUE;
                }
            }
        } while (Process32NextW(hSnapshot, &pe32));
    }
    
    CloseHandle(hSnapshot);
    return FALSE;
}

// Применение профиля игры
BOOL GameProfileManager::ApplyGameProfile(const GAME_PROFILE& profile) {
    std::wcout << L"Applying game profile: " << profile.gameName << std::endl;
    
    g_currentProfile = profile;
    g_gameOptimizationActive = TRUE;
    
    // Отключаем фоновые службы
    if (profile.disableBackgroundServices) {
        DisableBackgroundServices(profile.servicesToDisable);
    }
    
    // Отключаем IDLE
    if (profile.disableIdle) {
        DisableIdleForGame();
    }
    
    // Устанавливаем OCCUPIED_CORES
    if (profile.occupiedCores) {
        SetOccupiedCores(profile.occupiedCoresMask, profile.weakCoresMask);
    }
    
    // Устанавливаем MMCSS приоритет
    if (profile.mmcssPriority > 0) {
        SetMMCSSPriority(profile.mmcssPriority);
    }
    
    // Оптимизируем системные потоки
    OptimizeSystemThreads(profile);
    
    LogProfileApplication(profile);
    return TRUE;
}

// Восстановление системных настроек
BOOL GameProfileManager::RestoreSystemSettings() {
    std::wcout << L"Restoring system settings..." << std::endl;
    
    g_gameOptimizationActive = FALSE;
    
    // Восстанавливаем фоновые службы
    EnableAllBackgroundServices();
    
    // Восстанавливаем IDLE
    EnableIdleAfterGame();
    
    // Очищаем OCCUPIED_CORES
    ClearOccupiedCores();
    
    // Восстанавливаем MMCSS приоритет
    RestoreMMCSSPriority();
    
    return TRUE;
}

// Получение профиля для игры
GAME_PROFILE GameProfileManager::GetProfileForGame(const std::wstring& gameName) {
    GAME_PROFILE profile;
    ZeroMemory(&profile, sizeof(profile));
    
    // Предустановленные профили для популярных игр
    if (gameName.find(L"cs2") != std::wstring::npos) {
        profile.gameName = L"Counter-Strike 2";
        profile.processName = L"cs2.exe";
        profile.threadPriority = THREAD_PRIORITY_TIME_CRITICAL;
        profile.affinityMask = 0xFFFFFFFF;
        profile.idealProcessor = 0;
        profile.disableIdle = TRUE;
        profile.occupiedCores = TRUE;
        profile.occupiedCoresMask = 0x0000000F; // Первые 4 ядра для игры
        profile.weakCoresMask = 0xFFFFFFF0; // Остальные ядра для системы
        profile.realtimeMode = TRUE;
        profile.mmcssPriority = 3; // Максимальный приоритет
        profile.disableBackgroundServices = TRUE;
        profile.servicesToDisable = {L"Spooler", L"Fax", L"WSearch", L"BITS"};
    }
    else if (gameName.find(L"valorant") != std::wstring::npos) {
        profile.gameName = L"Valorant";
        profile.processName = L"valorant.exe";
        profile.threadPriority = THREAD_PRIORITY_TIME_CRITICAL;
        profile.affinityMask = 0xFFFFFFFF;
        profile.idealProcessor = 0;
        profile.disableIdle = TRUE;
        profile.occupiedCores = TRUE;
        profile.occupiedCoresMask = 0x0000000F;
        profile.weakCoresMask = 0xFFFFFFF0;
        profile.realtimeMode = TRUE;
        profile.mmcssPriority = 3;
        profile.disableBackgroundServices = TRUE;
        profile.servicesToDisable = {L"Spooler", L"Fax", L"WSearch", L"BITS", L"Themes"};
    }
    // Добавить другие игры...
    
    return profile;
}

// Отключение фоновых служб
BOOL GameProfileManager::DisableBackgroundServices(const std::vector<std::wstring>& services) {
    SC_HANDLE hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!hSCManager) {
        return FALSE;
    }
    
    for (const auto& serviceName : services) {
        SC_HANDLE hService = OpenService(hSCManager, serviceName.c_str(), SERVICE_STOP);
        if (hService) {
            SERVICE_STATUS status;
            if (ControlService(hService, SERVICE_CONTROL_STOP, &status)) {
                g_disabledServices.push_back(serviceName);
                std::wcout << L"Disabled service: " << serviceName << std::endl;
            }
            CloseServiceHandle(hService);
        }
    }
    
    CloseServiceHandle(hSCManager);
    return TRUE;
}

// Включение фоновых служб
BOOL GameProfileManager::EnableBackgroundServices(const std::vector<std::wstring>& services) {
    SC_HANDLE hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!hSCManager) {
        return FALSE;
    }
    
    for (const auto& serviceName : services) {
        SC_HANDLE hService = OpenService(hSCManager, serviceName.c_str(), SERVICE_START);
        if (hService) {
            if (StartService(hService, 0, NULL)) {
                std::wcout << L"Enabled service: " << serviceName << std::endl;
            }
            CloseServiceHandle(hService);
        }
    }
    
    CloseServiceHandle(hSCManager);
    return TRUE;
}

// Включение всех фоновых служб
BOOL GameProfileManager::EnableAllBackgroundServices() {
    return EnableBackgroundServices(g_disabledServices);
}

// Отключение IDLE для игры
BOOL GameProfileManager::DisableIdleForGame() {
    // Здесь можно использовать kernel driver для отключения IDLE
    std::wcout << L"Disabling IDLE for game..." << std::endl;
    g_originalIdleState = FALSE;
    return TRUE;
}

// Включение IDLE после игры
BOOL GameProfileManager::EnableIdleAfterGame() {
    std::wcout << L"Enabling IDLE after game..." << std::endl;
    g_originalIdleState = TRUE;
    return TRUE;
}

// Установка OCCUPIED_CORES
BOOL GameProfileManager::SetOccupiedCores(DWORD occupiedMask, DWORD weakMask) {
    // Здесь можно использовать kernel driver для установки OCCUPIED_CORES
    std::wcout << L"Setting OCCUPIED_CORES: " << std::hex << occupiedMask << L", WEAK_CORES: " << weakMask << std::dec << std::endl;
    return TRUE;
}

// Очистка OCCUPIED_CORES
BOOL GameProfileManager::ClearOccupiedCores() {
    std::wcout << L"Clearing OCCUPIED_CORES..." << std::endl;
    return TRUE;
}

// Установка MMCSS приоритета
BOOL GameProfileManager::SetMMCSSPriority(DWORD priority) {
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, 
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile", 
        0, KEY_WRITE, &hKey);
    
    if (result == ERROR_SUCCESS) {
        // Сохраняем оригинальный приоритет
        DWORD dataSize = sizeof(DWORD);
        RegQueryValueEx(hKey, L"SystemResponsiveness", NULL, NULL, (LPBYTE)&g_originalMMCSSPriority, &dataSize);
        
        // Устанавливаем новый приоритет
        RegSetValueEx(hKey, L"SystemResponsiveness", 0, REG_DWORD, (LPBYTE)&priority, sizeof(DWORD));
        RegCloseKey(hKey);
        
        std::wcout << L"Set MMCSS priority to: " << priority << std::endl;
        return TRUE;
    }
    
    return FALSE;
}

// Восстановление MMCSS приоритета
BOOL GameProfileManager::RestoreMMCSSPriority() {
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, 
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile", 
        0, KEY_WRITE, &hKey);
    
    if (result == ERROR_SUCCESS) {
        RegSetValueEx(hKey, L"SystemResponsiveness", 0, REG_DWORD, (LPBYTE)&g_originalMMCSSPriority, sizeof(DWORD));
        RegCloseKey(hKey);
        
        std::wcout << L"Restored MMCSS priority to: " << g_originalMMCSSPriority << std::endl;
        return TRUE;
    }
    
    return FALSE;
}

// Оптимизация системных потоков
BOOL GameProfileManager::OptimizeSystemThreads(const GAME_PROFILE& profile) {
    std::wcout << L"Optimizing system threads..." << std::endl;
    
    // Здесь можно использовать kernel driver для оптимизации системных потоков
    // Включая управление потоками System и CSRSS
    
    return TRUE;
}

// Функции логирования
void GameProfileManager::LogGameDetection(const std::wstring& gameName) {
    std::wcout << L"Game detected: " << gameName << std::endl;
}

void GameProfileManager::LogProfileApplication(const GAME_PROFILE& profile) {
    std::wcout << L"Applied profile: " << profile.gameName << std::endl;
    std::wcout << L"Thread Priority: " << profile.threadPriority << std::endl;
    std::wcout << L"Affinity Mask: 0x" << std::hex << profile.affinityMask << std::dec << std::endl;
    std::wcout << L"Disable Idle: " << (profile.disableIdle ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Occupied Cores: " << (profile.occupiedCores ? L"Yes" : L"No") << std::endl;
    std::wcout << L"MMCSS Priority: " << profile.mmcssPriority << std::endl;
}

void GameProfileManager::LogOptimizationResults(BOOL success) {
    std::wcout << L"Optimization result: " << (success ? L"SUCCESS" : L"FAILED") << std::endl;
}
