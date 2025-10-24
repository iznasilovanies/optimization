#include "SystemAnalyzer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <psapi.h>
#include <winternl.h>
#include <lmcons.h>
#include <intrin.h>

// Функция для получения строки бренда процессора
std::wstring SystemAnalyzer::GetProcessorBrandString() {
    int CPUInfo[4] = {-1};
    char CPUBrandString[0x40] = {0};
    
    // Получаем информацию о процессоре
    __cpuid(CPUInfo, 0x80000000);
    unsigned int nExIds = CPUInfo[0];
    
    memset(CPUBrandString, 0, sizeof(CPUBrandString));
    
    // Получаем строку бренда процессора
    for (unsigned int i = 0x80000000; i <= nExIds; ++i) {
        __cpuid(CPUInfo, i);
        
        if (i == 0x80000002)
            memcpy(CPUBrandString, CPUInfo, sizeof(CPUInfo));
        else if (i == 0x80000003)
            memcpy(CPUBrandString + 16, CPUInfo, sizeof(CPUInfo));
        else if (i == 0x80000004)
            memcpy(CPUBrandString + 32, CPUInfo, sizeof(CPUInfo));
    }
    
    // Конвертируем в wstring
    std::wstring result;
    int len = MultiByteToWideChar(CP_ACP, 0, CPUBrandString, -1, NULL, 0);
    if (len > 0) {
        result.resize(len - 1);
        MultiByteToWideChar(CP_ACP, 0, CPUBrandString, -1, &result[0], len);
    }
    
    return result;
}

// Функция для получения количества логических процессоров
DWORD SystemAnalyzer::GetLogicalProcessorCount() {
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return si.dwNumberOfProcessors;
}

// Функция для получения количества физических процессоров
DWORD SystemAnalyzer::GetPhysicalProcessorCount() {
    DWORD logicalCount = GetLogicalProcessorCount();
    // Для простоты считаем, что физических процессоров в 2 раза меньше логических
    // В реальности нужно использовать GetLogicalProcessorInformation
    return logicalCount / 2;
}

// Функция для получения общего объема памяти в МБ
DWORD SystemAnalyzer::GetTotalMemoryMB() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);
    return (DWORD)(memInfo.ullTotalPhys / (1024 * 1024));
}

// Функция для определения AMD процессора
BOOL SystemAnalyzer::IsAMDProcessor() {
    std::wstring brand = GetProcessorBrandString();
    std::transform(brand.begin(), brand.end(), brand.begin(), ::tolower);
    return brand.find(L"amd") != std::wstring::npos;
}

// Функция для определения Intel процессора
BOOL SystemAnalyzer::IsIntelProcessor() {
    std::wstring brand = GetProcessorBrandString();
    std::transform(brand.begin(), brand.end(), brand.begin(), ::tolower);
    return brand.find(L"intel") != std::wstring::npos;
}

// Функция для определения NVIDIA GPU
BOOL SystemAnalyzer::IsNVidiaGPU() {
    // Простая проверка через реестр
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, 
        L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}", 
        0, KEY_READ, &hKey);
    
    if (result != ERROR_SUCCESS) {
        return FALSE;
    }
    
    // Проверяем подразделы на наличие NVIDIA
    DWORD index = 0;
    WCHAR subKeyName[256];
    DWORD subKeyNameSize = sizeof(subKeyName);
    
    while (RegEnumKeyEx(hKey, index++, subKeyName, &subKeyNameSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) {
        HKEY hSubKey;
        if (RegOpenKeyEx(hKey, subKeyName, 0, KEY_READ, &hSubKey) == ERROR_SUCCESS) {
            WCHAR driverDesc[256];
            DWORD driverDescSize = sizeof(driverDesc);
            
            if (RegQueryValueEx(hSubKey, L"DriverDesc", NULL, NULL, (LPBYTE)driverDesc, &driverDescSize) == ERROR_SUCCESS) {
                std::wstring desc(driverDesc);
                std::transform(desc.begin(), desc.end(), desc.begin(), ::tolower);
                if (desc.find(L"nvidia") != std::wstring::npos) {
                    RegCloseKey(hSubKey);
                    RegCloseKey(hKey);
                    return TRUE;
                }
            }
            RegCloseKey(hSubKey);
        }
        subKeyNameSize = sizeof(subKeyName);
    }
    
    RegCloseKey(hKey);
    return FALSE;
}

// Функция для определения AMD GPU
BOOL SystemAnalyzer::IsAMDGPU() {
    // Аналогично NVIDIA, но ищем AMD
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, 
        L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}", 
        0, KEY_READ, &hKey);
    
    if (result != ERROR_SUCCESS) {
        return FALSE;
    }
    
    DWORD index = 0;
    WCHAR subKeyName[256];
    DWORD subKeyNameSize = sizeof(subKeyName);
    
    while (RegEnumKeyEx(hKey, index++, subKeyName, &subKeyNameSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) {
        HKEY hSubKey;
        if (RegOpenKeyEx(hKey, subKeyName, 0, KEY_READ, &hSubKey) == ERROR_SUCCESS) {
            WCHAR driverDesc[256];
            DWORD driverDescSize = sizeof(driverDesc);
            
            if (RegQueryValueEx(hSubKey, L"DriverDesc", NULL, NULL, (LPBYTE)driverDesc, &driverDescSize) == ERROR_SUCCESS) {
                std::wstring desc(driverDesc);
                std::transform(desc.begin(), desc.end(), desc.begin(), ::tolower);
                if (desc.find(L"amd") != std::wstring::npos || desc.find(L"radeon") != std::wstring::npos) {
                    RegCloseKey(hSubKey);
                    RegCloseKey(hKey);
                    return TRUE;
                }
            }
            RegCloseKey(hSubKey);
        }
        subKeyNameSize = sizeof(subKeyName);
    }
    
    RegCloseKey(hKey);
    return FALSE;
}

// Функция для анализа системы
SYSTEM_INFO_EXTENDED SystemAnalyzer::AnalyzeSystem() {
    SYSTEM_INFO_EXTENDED info;
    ZeroMemory(&info, sizeof(info));
    
    // Базовая информация о системе
    GetSystemInfo(&info.basicInfo);
    info.processorCount = info.basicInfo.dwNumberOfProcessors;
    info.logicalProcessorCount = GetLogicalProcessorCount();
    info.physicalProcessorCount = GetPhysicalProcessorCount();
    info.processorArchitecture = info.basicInfo.wProcessorArchitecture;
    info.processorLevel = info.basicInfo.wProcessorLevel;
    info.processorRevision = info.basicInfo.wProcessorRevision;
    info.processorBrandString = GetProcessorBrandString();
    info.memoryMB = GetTotalMemoryMB();
    info.memoryGB = info.memoryMB / 1024;
    
    // Получаем имя компьютера и пользователя
    WCHAR computerName[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD computerNameSize = sizeof(computerName);
    GetComputerName(computerName, &computerNameSize);
    info.computerName = computerName;
    
    WCHAR userName[256];
    DWORD userNameSize = sizeof(userName);
    GetUserName(userName, &userNameSize);
    info.userName = userName;
    
    // Определяем тип процессора
    info.isAMD = IsAMDProcessor();
    info.isIntel = IsIntelProcessor();
    
    // Определяем тип GPU
    info.isNVidia = IsNVidiaGPU();
    info.isAMD_GPU = IsAMDGPU();
    
    // Определяем тип системы
    info.isHighEndSystem = (info.logicalProcessorCount >= 8 && info.memoryGB >= 16);
    info.isGamingSystem = (info.isNVidia || info.isAMD_GPU) && info.isHighEndSystem;
    
    // Вычисляем оптимальные значения
    info.recommendedThreadPriority = CalculateOptimalThreadPriority(info.logicalProcessorCount, info.memoryGB);
    info.recommendedAffinityMask = CalculateOptimalAffinityMask(info.logicalProcessorCount, info.isAMD);
    info.recommendedQuantumUnit = CalculateOptimalQuantumUnit(info.logicalProcessorCount);
    info.recommendedCCDCount = CalculateOptimalCCDCount(info.logicalProcessorCount, info.isAMD);
    info.recommendedReservedCores = CalculateOptimalReservedCores(info.logicalProcessorCount, info.isAMD);
    info.recommendedDisableIdle = ShouldDisableIdle(info.logicalProcessorCount, info.isGamingSystem);
    info.recommendedInterruptAffinity = CalculateOptimalInterruptAffinity(info.logicalProcessorCount);
    info.recommendedDPCAffinity = CalculateOptimalDPCAffinity(info.logicalProcessorCount);
    info.recommendedMMCSSPriority = CalculateOptimalMMCSSPriority(info.isGamingSystem);
    info.recommendedAudioPriority = CalculateOptimalAudioPriority(info.isGamingSystem);
    info.recommendedUSBOptimization = CalculateOptimalUSBOptimization(info.isGamingSystem);
    info.recommendedNetworkOptimization = CalculateOptimalNetworkOptimization(info.isGamingSystem);
    info.recommendedGPUOptimization = CalculateOptimalGPUOptimization(info.isGamingSystem);
    info.recommendedDiskOptimization = CalculateOptimalDiskOptimization(info.isGamingSystem);
    
    return info;
}

// Функция для получения оптимального профиля
OPTIMIZATION_PROFILE SystemAnalyzer::GetOptimalProfile(const SYSTEM_INFO_EXTENDED& systemInfo) {
    OPTIMIZATION_PROFILE profile;
    ZeroMemory(&profile, sizeof(profile));
    
    // Определяем тип профиля на основе анализа системы
    if (systemInfo.isGamingSystem) {
        profile.profileName = L"Gaming";
    } else if (systemInfo.isHighEndSystem) {
        profile.profileName = L"Performance";
    } else {
        profile.profileName = L"Balanced";
    }
    
    // Заполняем профиль оптимальными значениями
    profile.threadPriority = systemInfo.recommendedThreadPriority;
    profile.affinityMask = systemInfo.recommendedAffinityMask;
    profile.quantumUnit = systemInfo.recommendedQuantumUnit;
    profile.ccdCount = systemInfo.recommendedCCDCount;
    profile.reservedCores = systemInfo.recommendedReservedCores;
    profile.disableIdle = systemInfo.recommendedDisableIdle;
    profile.interruptAffinity = systemInfo.recommendedInterruptAffinity;
    profile.dpcAffinity = systemInfo.recommendedDPCAffinity;
    profile.mmcssPriority = systemInfo.recommendedMMCSSPriority;
    profile.audioPriority = systemInfo.recommendedAudioPriority;
    profile.usbOptimization = systemInfo.recommendedUSBOptimization;
    profile.networkOptimization = systemInfo.recommendedNetworkOptimization;
    profile.gpuOptimization = systemInfo.recommendedGPUOptimization;
    profile.diskOptimization = systemInfo.recommendedDiskOptimization;
    profile.enableKernelOptimizations = TRUE;
    profile.enableStealthMode = systemInfo.isGamingSystem;
    
    return profile;
}

// Функция для создания пользовательского профиля
OPTIMIZATION_PROFILE SystemAnalyzer::CreateCustomProfile(const SYSTEM_INFO_EXTENDED& systemInfo) {
    OPTIMIZATION_PROFILE profile;
    ZeroMemory(&profile, sizeof(profile));
    
    profile.profileName = L"Custom";
    
    // Используем рекомендуемые значения как основу
    profile.threadPriority = systemInfo.recommendedThreadPriority;
    profile.affinityMask = systemInfo.recommendedAffinityMask;
    profile.quantumUnit = systemInfo.recommendedQuantumUnit;
    profile.ccdCount = systemInfo.recommendedCCDCount;
    profile.reservedCores = systemInfo.recommendedReservedCores;
    profile.disableIdle = systemInfo.recommendedDisableIdle;
    profile.interruptAffinity = systemInfo.recommendedInterruptAffinity;
    profile.dpcAffinity = systemInfo.recommendedDPCAffinity;
    profile.mmcssPriority = systemInfo.recommendedMMCSSPriority;
    profile.audioPriority = systemInfo.recommendedAudioPriority;
    profile.usbOptimization = systemInfo.recommendedUSBOptimization;
    profile.networkOptimization = systemInfo.recommendedNetworkOptimization;
    profile.gpuOptimization = systemInfo.recommendedGPUOptimization;
    profile.diskOptimization = systemInfo.recommendedDiskOptimization;
    profile.enableKernelOptimizations = TRUE;
    profile.enableStealthMode = FALSE;
    
    return profile;
}

// Функции для вычисления оптимальных значений
DWORD SystemAnalyzer::CalculateOptimalThreadPriority(DWORD processorCount, DWORD memoryGB) {
    if (processorCount >= 16 && memoryGB >= 32) {
        return THREAD_PRIORITY_HIGHEST;
    } else if (processorCount >= 8 && memoryGB >= 16) {
        return THREAD_PRIORITY_ABOVE_NORMAL;
    } else {
        return THREAD_PRIORITY_NORMAL;
    }
}

DWORD SystemAnalyzer::CalculateOptimalAffinityMask(DWORD processorCount, BOOL isAMD) {
    if (processorCount >= 16) {
        return 0xFFFFFFFF; // Используем первые 32 ядра
    } else if (processorCount >= 8) {
        return 0xFFFFFFFF; // Используем первые 32 ядра
    } else {
        return (DWORD)((1ULL << processorCount) - 1); // Используем все доступные ядра
    }
}

DWORD SystemAnalyzer::CalculateOptimalQuantumUnit(DWORD processorCount) {
    if (processorCount >= 16) {
        return 6; // Больший квант для высокопроизводительных систем
    } else if (processorCount >= 8) {
        return 4; // Средний квант
    } else {
        return 2; // Меньший квант для систем с малым количеством ядер
    }
}

DWORD SystemAnalyzer::CalculateOptimalCCDCount(DWORD processorCount, BOOL isAMD) {
    if (!isAMD) {
        return 0; // CCD только для AMD
    }
    
    if (processorCount >= 16) {
        return 2; // Два CCD для высокопроизводительных AMD процессоров
    } else if (processorCount >= 8) {
        return 1; // Один CCD для средних AMD процессоров
    } else {
        return 0; // CCD не нужен для маломощных процессоров
    }
}

DWORD SystemAnalyzer::CalculateOptimalReservedCores(DWORD processorCount, BOOL isAMD) {
    if (processorCount >= 16) {
        return 2; // Резервируем 2 ядра для системных задач
    } else if (processorCount >= 8) {
        return 1; // Резервируем 1 ядро
    } else {
        return 0; // Не резервируем ядра для маломощных систем
    }
}

BOOL SystemAnalyzer::ShouldDisableIdle(DWORD processorCount, BOOL isGamingSystem) {
    return isGamingSystem && processorCount >= 8;
}

DWORD SystemAnalyzer::CalculateOptimalInterruptAffinity(DWORD processorCount) {
    if (processorCount >= 16) {
        return 0x0000000F; // Распределяем прерывания по первым 4 ядрам
    } else if (processorCount >= 8) {
        return 0x00000003; // Распределяем прерывания по первым 2 ядрам
    } else {
        return 0x00000001; // Используем только первое ядро
    }
}

DWORD SystemAnalyzer::CalculateOptimalDPCAffinity(DWORD processorCount) {
    return CalculateOptimalInterruptAffinity(processorCount);
}

DWORD SystemAnalyzer::CalculateOptimalMMCSSPriority(BOOL isGamingSystem) {
    return isGamingSystem ? 3 : 2; // Высокий приоритет для игр
}

DWORD SystemAnalyzer::CalculateOptimalAudioPriority(BOOL isGamingSystem) {
    return isGamingSystem ? 2 : 1; // Высокий приоритет аудио для игр
}

DWORD SystemAnalyzer::CalculateOptimalUSBOptimization(BOOL isGamingSystem) {
    return isGamingSystem ? 1 : 0; // Оптимизация USB для игр
}

DWORD SystemAnalyzer::CalculateOptimalNetworkOptimization(BOOL isGamingSystem) {
    return isGamingSystem ? 2 : 1; // Высокая оптимизация сети для игр
}

DWORD SystemAnalyzer::CalculateOptimalGPUOptimization(BOOL isGamingSystem) {
    return isGamingSystem ? 3 : 1; // Максимальная оптимизация GPU для игр
}

DWORD SystemAnalyzer::CalculateOptimalDiskOptimization(BOOL isGamingSystem) {
    return isGamingSystem ? 2 : 1; // Высокая оптимизация диска для игр
}

// Функция для валидации профиля оптимизации
BOOL SystemAnalyzer::ValidateOptimizationProfile(const OPTIMIZATION_PROFILE& profile) {
    // Проверяем основные параметры
    if (profile.threadPriority < THREAD_PRIORITY_IDLE || profile.threadPriority > THREAD_PRIORITY_TIME_CRITICAL) {
        return FALSE;
    }
    
    if (profile.quantumUnit < 1 || profile.quantumUnit > 6) {
        return FALSE;
    }
    
    if (profile.ccdCount > 8) { // Максимум 8 CCD
        return FALSE;
    }
    
    if (profile.reservedCores > 4) { // Максимум 4 резервных ядра
        return FALSE;
    }
    
    return TRUE;
}

// Функция для тестирования значений оптимизации
BOOL SystemAnalyzer::TestOptimizationValues(const OPTIMIZATION_PROFILE& profile) {
    // Простой тест стабильности системы
    HANDLE hThread = GetCurrentThread();
    DWORD originalPriority = GetThreadPriority(hThread);
    
    // Тестируем изменение приоритета
    if (SetThreadPriority(hThread, profile.threadPriority)) {
        SetThreadPriority(hThread, originalPriority);
        return TRUE;
    }
    
    return FALSE;
}

// Функция для проверки стабильности системы после оптимизации
BOOL SystemAnalyzer::IsSystemStableAfterOptimization(const OPTIMIZATION_PROFILE& profile) {
    // Простая проверка - тестируем основные функции
    return TestOptimizationValues(profile);
}

// Функция для сохранения профиля в реестр
BOOL SystemAnalyzer::SaveProfileToRegistry(const OPTIMIZATION_PROFILE& profile, const std::wstring& profileName) {
    HKEY hKey;
    std::wstring keyPath = L"SOFTWARE\\AUTOTWEAK\\Profiles\\" + profileName;
    
    LONG result = RegCreateKeyEx(HKEY_CURRENT_USER, keyPath.c_str(), 0, NULL, 
        REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hKey, NULL);
    
    if (result != ERROR_SUCCESS) {
        return FALSE;
    }
    
    // Сохраняем параметры профиля
    RegSetValueEx(hKey, L"ThreadPriority", 0, REG_DWORD, (LPBYTE)&profile.threadPriority, sizeof(DWORD));
    RegSetValueEx(hKey, L"AffinityMask", 0, REG_QWORD, (LPBYTE)&profile.affinityMask, sizeof(DWORD64));
    RegSetValueEx(hKey, L"QuantumUnit", 0, REG_DWORD, (LPBYTE)&profile.quantumUnit, sizeof(DWORD));
    RegSetValueEx(hKey, L"CCDCount", 0, REG_DWORD, (LPBYTE)&profile.ccdCount, sizeof(DWORD));
    RegSetValueEx(hKey, L"ReservedCores", 0, REG_DWORD, (LPBYTE)&profile.reservedCores, sizeof(DWORD));
    RegSetValueEx(hKey, L"DisableIdle", 0, REG_DWORD, (LPBYTE)&profile.disableIdle, sizeof(DWORD));
    RegSetValueEx(hKey, L"InterruptAffinity", 0, REG_DWORD, (LPBYTE)&profile.interruptAffinity, sizeof(DWORD));
    RegSetValueEx(hKey, L"DPCAffinity", 0, REG_DWORD, (LPBYTE)&profile.dpcAffinity, sizeof(DWORD));
    RegSetValueEx(hKey, L"MMCSSPriority", 0, REG_DWORD, (LPBYTE)&profile.mmcssPriority, sizeof(DWORD));
    RegSetValueEx(hKey, L"AudioPriority", 0, REG_DWORD, (LPBYTE)&profile.audioPriority, sizeof(DWORD));
    RegSetValueEx(hKey, L"USBOptimization", 0, REG_DWORD, (LPBYTE)&profile.usbOptimization, sizeof(DWORD));
    RegSetValueEx(hKey, L"NetworkOptimization", 0, REG_DWORD, (LPBYTE)&profile.networkOptimization, sizeof(DWORD));
    RegSetValueEx(hKey, L"GPUOptimization", 0, REG_DWORD, (LPBYTE)&profile.gpuOptimization, sizeof(DWORD));
    RegSetValueEx(hKey, L"DiskOptimization", 0, REG_DWORD, (LPBYTE)&profile.diskOptimization, sizeof(DWORD));
    RegSetValueEx(hKey, L"EnableKernelOptimizations", 0, REG_DWORD, (LPBYTE)&profile.enableKernelOptimizations, sizeof(DWORD));
    RegSetValueEx(hKey, L"EnableStealthMode", 0, REG_DWORD, (LPBYTE)&profile.enableStealthMode, sizeof(DWORD));
    
    RegCloseKey(hKey);
    return TRUE;
}

// Функция для загрузки профиля из реестра
OPTIMIZATION_PROFILE SystemAnalyzer::LoadProfileFromRegistry(const std::wstring& profileName) {
    OPTIMIZATION_PROFILE profile;
    ZeroMemory(&profile, sizeof(profile));
    
    HKEY hKey;
    std::wstring keyPath = L"SOFTWARE\\AUTOTWEAK\\Profiles\\" + profileName;
    
    LONG result = RegOpenKeyEx(HKEY_CURRENT_USER, keyPath.c_str(), 0, KEY_READ, &hKey);
    
    if (result != ERROR_SUCCESS) {
        return profile;
    }
    
    DWORD dataSize;
    
    // Загружаем параметры профиля
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"ThreadPriority", NULL, NULL, (LPBYTE)&profile.threadPriority, &dataSize);
    
    dataSize = sizeof(DWORD64);
    RegQueryValueEx(hKey, L"AffinityMask", NULL, NULL, (LPBYTE)&profile.affinityMask, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"QuantumUnit", NULL, NULL, (LPBYTE)&profile.quantumUnit, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"CCDCount", NULL, NULL, (LPBYTE)&profile.ccdCount, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"ReservedCores", NULL, NULL, (LPBYTE)&profile.reservedCores, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"DisableIdle", NULL, NULL, (LPBYTE)&profile.disableIdle, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"InterruptAffinity", NULL, NULL, (LPBYTE)&profile.interruptAffinity, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"DPCAffinity", NULL, NULL, (LPBYTE)&profile.dpcAffinity, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"MMCSSPriority", NULL, NULL, (LPBYTE)&profile.mmcssPriority, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"AudioPriority", NULL, NULL, (LPBYTE)&profile.audioPriority, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"USBOptimization", NULL, NULL, (LPBYTE)&profile.usbOptimization, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"NetworkOptimization", NULL, NULL, (LPBYTE)&profile.networkOptimization, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"GPUOptimization", NULL, NULL, (LPBYTE)&profile.gpuOptimization, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"DiskOptimization", NULL, NULL, (LPBYTE)&profile.diskOptimization, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"EnableKernelOptimizations", NULL, NULL, (LPBYTE)&profile.enableKernelOptimizations, &dataSize);
    
    dataSize = sizeof(DWORD);
    RegQueryValueEx(hKey, L"EnableStealthMode", NULL, NULL, (LPBYTE)&profile.enableStealthMode, &dataSize);
    
    RegCloseKey(hKey);
    return profile;
}

// Функция для получения списка доступных профилей
std::vector<std::wstring> SystemAnalyzer::GetAvailableProfiles() {
    std::vector<std::wstring> profiles;
    
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_CURRENT_USER, L"SOFTWARE\\AUTOTWEAK\\Profiles", 0, KEY_READ, &hKey);
    
    if (result != ERROR_SUCCESS) {
        return profiles;
    }
    
    DWORD index = 0;
    WCHAR subKeyName[256];
    DWORD subKeyNameSize = sizeof(subKeyName);
    
    while (RegEnumKeyEx(hKey, index++, subKeyName, &subKeyNameSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) {
        profiles.push_back(subKeyName);
        subKeyNameSize = sizeof(subKeyName);
    }
    
    RegCloseKey(hKey);
    return profiles;
}

// Функции для логирования
void SystemAnalyzer::LogSystemAnalysis(const SYSTEM_INFO_EXTENDED& systemInfo) {
    std::wcout << L"=== SYSTEM ANALYSIS ===" << std::endl;
    std::wcout << L"Processor: " << systemInfo.processorBrandString << std::endl;
    std::wcout << L"Logical Processors: " << systemInfo.logicalProcessorCount << std::endl;
    std::wcout << L"Physical Processors: " << systemInfo.physicalProcessorCount << std::endl;
    std::wcout << L"Memory: " << systemInfo.memoryGB << L" GB" << std::endl;
    std::wcout << L"Computer: " << systemInfo.computerName << std::endl;
    std::wcout << L"User: " << systemInfo.userName << std::endl;
    std::wcout << L"AMD Processor: " << (systemInfo.isAMD ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Intel Processor: " << (systemInfo.isIntel ? L"Yes" : L"No") << std::endl;
    std::wcout << L"NVIDIA GPU: " << (systemInfo.isNVidia ? L"Yes" : L"No") << std::endl;
    std::wcout << L"AMD GPU: " << (systemInfo.isAMD_GPU ? L"Yes" : L"No") << std::endl;
    std::wcout << L"High-End System: " << (systemInfo.isHighEndSystem ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Gaming System: " << (systemInfo.isGamingSystem ? L"Yes" : L"No") << std::endl;
    std::wcout << L"======================" << std::endl;
}

void SystemAnalyzer::LogOptimizationProfile(const OPTIMIZATION_PROFILE& profile) {
    std::wcout << L"=== OPTIMIZATION PROFILE ===" << std::endl;
    std::wcout << L"Profile Name: " << profile.profileName << std::endl;
    std::wcout << L"Thread Priority: " << profile.threadPriority << std::endl;
    std::wcout << L"Affinity Mask: 0x" << std::hex << profile.affinityMask << std::dec << std::endl;
    std::wcout << L"Quantum Unit: " << profile.quantumUnit << std::endl;
    std::wcout << L"CCD Count: " << profile.ccdCount << std::endl;
    std::wcout << L"Reserved Cores: " << profile.reservedCores << std::endl;
    std::wcout << L"Disable Idle: " << (profile.disableIdle ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Interrupt Affinity: 0x" << std::hex << profile.interruptAffinity << std::dec << std::endl;
    std::wcout << L"DPC Affinity: 0x" << std::hex << profile.dpcAffinity << std::dec << std::endl;
    std::wcout << L"MMCSS Priority: " << profile.mmcssPriority << std::endl;
    std::wcout << L"Audio Priority: " << profile.audioPriority << std::endl;
    std::wcout << L"USB Optimization: " << profile.usbOptimization << std::endl;
    std::wcout << L"Network Optimization: " << profile.networkOptimization << std::endl;
    std::wcout << L"GPU Optimization: " << profile.gpuOptimization << std::endl;
    std::wcout << L"Disk Optimization: " << profile.diskOptimization << std::endl;
    std::wcout << L"Enable Kernel Optimizations: " << (profile.enableKernelOptimizations ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Enable Stealth Mode: " << (profile.enableStealthMode ? L"Yes" : L"No") << std::endl;
    std::wcout << L"===========================" << std::endl;
}

void SystemAnalyzer::LogOptimizationResults(const OPTIMIZATION_PROFILE& profile, BOOL success) {
    std::wcout << L"=== OPTIMIZATION RESULTS ===" << std::endl;
    std::wcout << L"Profile: " << profile.profileName << std::endl;
    std::wcout << L"Success: " << (success ? L"Yes" : L"No") << std::endl;
    std::wcout << L"===========================" << std::endl;
}
