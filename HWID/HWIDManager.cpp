#include "HWIDManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <winternl.h>
#include <intrin.h>

// Глобальные переменные
static std::wstring g_boundHWID;
static BOOL g_hwidBound = FALSE;
static SYSTEMTIME g_lastResetTime;
static BOOL g_weeklyResetEnabled = TRUE;

// Получение системного HWID
std::wstring HWIDManager::GetSystemHWID() {
    std::wstring hwid;
    
    // Получаем информацию о процессоре
    std::wstring cpuHWID = GetCPUHWID();
    
    // Получаем информацию о материнской плате
    std::wstring mbHWID = GetMotherboardHWID();
    
    // Получаем информацию о GPU
    std::wstring gpuHWID = GetGPUHWID();
    
    // Получаем информацию о RAM
    std::wstring ramHWID = GetRAMHWID();
    
    // Объединяем все компоненты
    hwid = cpuHWID + L"-" + mbHWID + L"-" + gpuHWID + L"-" + ramHWID;
    
    return hwid;
}

// Получение HWID процессора
std::wstring HWIDManager::GetCPUHWID() {
    std::wstring cpuHWID;
    
    // Получаем информацию о процессоре через CPUID
    int CPUInfo[4] = {-1};
    char CPUBrandString[0x40] = {0};
    
    __cpuid(CPUInfo, 0x80000000);
    unsigned int nExIds = CPUInfo[0];
    
    memset(CPUBrandString, 0, sizeof(CPUBrandString));
    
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
    int len = MultiByteToWideChar(CP_ACP, 0, CPUBrandString, -1, NULL, 0);
    if (len > 0) {
        cpuHWID.resize(len - 1);
        MultiByteToWideChar(CP_ACP, 0, CPUBrandString, -1, &cpuHWID[0], len);
    }
    
    return cpuHWID;
}

// Получение HWID материнской платы
std::wstring HWIDManager::GetMotherboardHWID() {
    std::wstring mbHWID;
    
    // Получаем серийный номер материнской платы
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, 
        L"HARDWARE\\DESCRIPTION\\System\\BIOS", 
        0, KEY_READ, &hKey);
    
    if (result == ERROR_SUCCESS) {
        WCHAR value[256];
        DWORD valueSize = sizeof(value);
        
        if (RegQueryValueEx(hKey, L"BaseBoardSerialNumber", NULL, NULL, (LPBYTE)value, &valueSize) == ERROR_SUCCESS) {
            mbHWID = value;
        }
        
        RegCloseKey(hKey);
    }
    
    return mbHWID;
}

// Получение HWID GPU
std::wstring HWIDManager::GetGPUHWID() {
    std::wstring gpuHWID;
    
    // Получаем информацию о GPU через реестр
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, 
        L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}", 
        0, KEY_READ, &hKey);
    
    if (result == ERROR_SUCCESS) {
        DWORD index = 0;
        WCHAR subKeyName[256];
        DWORD subKeyNameSize = sizeof(subKeyName);
        
        while (RegEnumKeyEx(hKey, index++, subKeyName, &subKeyNameSize, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) {
            HKEY hSubKey;
            if (RegOpenKeyEx(hKey, subKeyName, 0, KEY_READ, &hSubKey) == ERROR_SUCCESS) {
                WCHAR driverDesc[256];
                DWORD driverDescSize = sizeof(driverDesc);
                
                if (RegQueryValueEx(hSubKey, L"DriverDesc", NULL, NULL, (LPBYTE)driverDesc, &driverDescSize) == ERROR_SUCCESS) {
                    gpuHWID = driverDesc;
                    RegCloseKey(hSubKey);
                    break;
                }
                RegCloseKey(hSubKey);
            }
            subKeyNameSize = sizeof(subKeyName);
        }
        
        RegCloseKey(hKey);
    }
    
    return gpuHWID;
}

// Получение HWID RAM
std::wstring HWIDManager::GetRAMHWID() {
    std::wstring ramHWID;
    
    // Получаем информацию о RAM
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);
    
    // Конвертируем в строку
    std::wstringstream ss;
    ss << std::hex << memInfo.ullTotalPhys;
    ramHWID = ss.str();
    
    return ramHWID;
}

// Привязка к HWID
BOOL HWIDManager::BindToHWID(const std::wstring& hwid) {
    if (!ValidateHWID(hwid)) {
        return FALSE;
    }
    
    g_boundHWID = hwid;
    g_hwidBound = TRUE;
    
    // Сохраняем привязку в реестр
    HKEY hKey;
    LONG result = RegCreateKeyEx(HKEY_CURRENT_USER, 
        L"SOFTWARE\\AUTOTWEAK\\HWID", 
        0, NULL, REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hKey, NULL);
    
    if (result == ERROR_SUCCESS) {
        RegSetValueEx(hKey, L"BoundHWID", 0, REG_SZ, (LPBYTE)hwid.c_str(), (DWORD)(hwid.length() * sizeof(WCHAR)));
        
        // Сохраняем время последнего сброса
        SYSTEMTIME currentTime;
        GetSystemTime(&currentTime);
        RegSetValueEx(hKey, L"LastResetTime", 0, REG_BINARY, (LPBYTE)&currentTime, sizeof(SYSTEMTIME));
        
        RegCloseKey(hKey);
        return TRUE;
    }
    
    return FALSE;
}

// Отвязка от HWID
BOOL HWIDManager::UnbindFromHWID() {
    g_boundHWID.clear();
    g_hwidBound = FALSE;
    
    // Удаляем привязку из реестра
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_CURRENT_USER, 
        L"SOFTWARE\\AUTOTWEAK\\HWID", 
        0, KEY_WRITE, &hKey);
    
    if (result == ERROR_SUCCESS) {
        RegDeleteValue(hKey, L"BoundHWID");
        RegDeleteValue(hKey, L"LastResetTime");
        RegCloseKey(hKey);
        return TRUE;
    }
    
    return FALSE;
}

// Проверка привязки к HWID
BOOL HWIDManager::IsBoundToHWID() {
    return g_hwidBound;
}

// Получение привязанного HWID
std::wstring HWIDManager::GetBoundHWID() {
    return g_boundHWID;
}

// Сброс привязки HWID
BOOL HWIDManager::ResetHWIDBinding() {
    std::wcout << L"Resetting HWID binding..." << std::endl;
    
    // Отвязываем от текущего HWID
    UnbindFromHWID();
    
    // Привязываем к новому HWID
    std::wstring currentHWID = GetSystemHWID();
    return BindToHWID(currentHWID);
}

// Проверка необходимости сброса
BOOL HWIDManager::IsResetRequired() {
    if (!g_weeklyResetEnabled) {
        return FALSE;
    }
    
    // Получаем время последнего сброса
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_CURRENT_USER, 
        L"SOFTWARE\\AUTOTWEAK\\HWID", 
        0, KEY_READ, &hKey);
    
    if (result != ERROR_SUCCESS) {
        return TRUE; // Первый запуск
    }
    
    SYSTEMTIME lastResetTime;
    DWORD maskSize = sizeof(SYSTEMTIME);
    
    if (RegQueryValueEx(hKey, L"LastResetTime", NULL, NULL, (LPBYTE)&lastResetTime, &maskSize) != ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return TRUE; // Нет записи о времени
    }
    
    RegCloseKey(hKey);
    
    // Проверяем, прошла ли неделя
    SYSTEMTIME currentTime;
    GetSystemTime(&currentTime);
    
    // Простая проверка (в реальности нужна более точная логика)
    if (currentTime.wDayOfWeek == 0 && lastResetTime.wDayOfWeek != 0) {
        return TRUE;
    }
    
    return FALSE;
}

// Выполнение еженедельного сброса
BOOL HWIDManager::PerformWeeklyReset() {
    std::wcout << L"Performing weekly HWID reset..." << std::endl;
    
    if (IsResetRequired()) {
        ResetHWIDBinding();
        
        // Обновляем время последнего сброса
        HKEY hKey;
        LONG result = RegOpenKeyEx(HKEY_CURRENT_USER, 
            L"SOFTWARE\\AUTOTWEAK\\HWID", 
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            SYSTEMTIME currentTime;
            GetSystemTime(&currentTime);
            RegSetValueEx(hKey, L"LastResetTime", 0, REG_BINARY, (LPBYTE)&currentTime, sizeof(SYSTEMTIME));
            RegCloseKey(hKey);
        }
        
        return TRUE;
    }
    
    return FALSE;
}

// Валидация HWID
BOOL HWIDManager::ValidateHWID(const std::wstring& hwid) {
    if (hwid.empty()) {
        return FALSE;
    }
    
    // Проверяем длину HWID
    if (hwid.length() < 10) {
        return FALSE;
    }
    
    // Проверяем наличие необходимых компонентов
    if (hwid.find(L"-") == std::wstring::npos) {
        return FALSE;
    }
    
    return TRUE;
}

// Проверка валидности HWID
BOOL HWIDManager::IsHWIDValid() {
    return ValidateHWID(g_boundHWID);
}

// Функции логирования
void HWIDManager::LogHWIDInfo() {
    std::wcout << L"=== HWID INFORMATION ===" << std::endl;
    std::wcout << L"System HWID: " << GetSystemHWID() << std::endl;
    std::wcout << L"CPU HWID: " << GetCPUHWID() << std::endl;
    std::wcout << L"Motherboard HWID: " << GetMotherboardHWID() << std::endl;
    std::wcout << L"GPU HWID: " << GetGPUHWID() << std::endl;
    std::wcout << L"RAM HWID: " << GetRAMHWID() << std::endl;
    std::wcout << L"=======================" << std::endl;
}

void HWIDManager::LogBindingStatus() {
    std::wcout << L"=== HWID BINDING STATUS ===" << std::endl;
    std::wcout << L"Bound: " << (g_hwidBound ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Bound HWID: " << g_boundHWID << std::endl;
    std::wcout << L"Valid: " << (IsHWIDValid() ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Reset Required: " << (IsResetRequired() ? L"Yes" : L"No") << std::endl;
    std::wcout << L"===========================" << std::endl;
}

void HWIDManager::LogResetStatus() {
    std::wcout << L"=== HWID RESET STATUS ===" << std::endl;
    std::wcout << L"Weekly Reset Enabled: " << (g_weeklyResetEnabled ? L"Yes" : L"No") << std::endl;
    std::wcout << L"Reset Required: " << (IsResetRequired() ? L"Yes" : L"No") << std::endl;
    std::wcout << L"========================" << std::endl;
}
