#pragma once

#include <windows.h>
#include <string>
#include <vector>
#include <map>

// Структура для профиля игры
typedef struct _GAME_PROFILE {
    std::wstring gameName;
    std::wstring processName;
    std::wstring windowTitle;
    DWORD processId;
    DWORD threadPriority;
    DWORD affinityMask;
    DWORD idealProcessor;
    BOOL disableIdle;
    BOOL occupiedCores;
    DWORD occupiedCoresMask;
    DWORD weakCoresMask;
    BOOL realtimeMode;
    DWORD mmcssPriority;
    BOOL disableBackgroundServices;
    std::vector<std::wstring> servicesToDisable;
    std::vector<std::wstring> processesToOptimize;
} GAME_PROFILE, *PGAME_PROFILE;

// Предустановленные профили игр
#define PROFILE_CS2 "Counter-Strike 2"
#define PROFILE_VALORANT "Valorant"
#define PROFILE_APEX "Apex Legends"
#define PROFILE_FORTNITE "Fortnite"
#define PROFILE_WARZONE "Call of Duty: Warzone"
#define PROFILE_OVERWATCH "Overwatch 2"
#define PROFILE_LEAGUE "League of Legends"
#define PROFILE_DOTA2 "Dota 2"
#define PROFILE_RUST "Rust"
#define PROFILE_TARKOV "Escape from Tarkov"

class GameProfileManager {
public:
    // Основные функции управления профилями
    static BOOL InitializeGameProfiles();
    static BOOL DetectRunningGame();
    static BOOL ApplyGameProfile(const GAME_PROFILE& profile);
    static BOOL RestoreSystemSettings();
    
    // Функции работы с профилями
    static GAME_PROFILE GetProfileForGame(const std::wstring& gameName);
    static BOOL SaveCustomProfile(const GAME_PROFILE& profile);
    static BOOL LoadCustomProfile(const std::wstring& profileName);
    static std::vector<GAME_PROFILE> GetAllProfiles();
    
    // Функции управления играми
    static BOOL StartGameOptimization(DWORD processId);
    static BOOL StopGameOptimization();
    static BOOL IsGameRunning();
    static DWORD GetCurrentGameProcessId();
    
    // Функции управления службами
    static BOOL DisableBackgroundServices(const std::vector<std::wstring>& services);
    static BOOL EnableBackgroundServices(const std::vector<std::wstring>& services);
    static BOOL DisableAllBackgroundServices();
    static BOOL EnableAllBackgroundServices();
    
    // Функции управления процессами
    static BOOL OptimizeGameProcess(DWORD processId, const GAME_PROFILE& profile);
    static BOOL OptimizeGameThreads(DWORD processId, const GAME_PROFILE& profile);
    static BOOL SetProcessAffinity(DWORD processId, DWORD affinityMask);
    static BOOL SetProcessPriority(DWORD processId, DWORD priority);
    
    // Функции управления системными потоками
    static BOOL OptimizeSystemThreads(const GAME_PROFILE& profile);
    static BOOL SetSystemThreadAffinity(DWORD threadId, DWORD affinityMask);
    static BOOL SetSystemThreadPriority(DWORD threadId, DWORD priority);
    
    // Функции управления IDLE
    static BOOL DisableIdleForGame();
    static BOOL EnableIdleAfterGame();
    static BOOL IsIdleDisabled();
    
    // Функции управления OCCUPIED_CORES
    static BOOL SetOccupiedCores(DWORD occupiedMask, DWORD weakMask);
    static BOOL ClearOccupiedCores();
    
    // Функции управления MMCSS
    static BOOL SetMMCSSPriority(DWORD priority);
    static BOOL RestoreMMCSSPriority();
    
    // Функции логирования
    static void LogGameDetection(const std::wstring& gameName);
    static void LogProfileApplication(const GAME_PROFILE& profile);
    static void LogOptimizationResults(BOOL success);
    
    // Функции мониторинга
    static BOOL MonitorGamePerformance();
    static BOOL CheckGameStability();
    static BOOL GetGamePerformanceMetrics();
};



