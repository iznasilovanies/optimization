#pragma once

#include <windows.h>
#include <string>

class HWIDManager {
public:
    // Основные функции HWID
    static std::wstring GetSystemHWID();
    static std::wstring GetCPUHWID();
    static std::wstring GetMotherboardHWID();
    static std::wstring GetGPUHWID();
    static std::wstring GetRAMHWID();
    
    // Функции привязки
    static BOOL BindToHWID(const std::wstring& hwid);
    static BOOL UnbindFromHWID();
    static BOOL IsBoundToHWID();
    static std::wstring GetBoundHWID();
    
    // Функции сброса
    static BOOL ResetHWIDBinding();
    static BOOL IsResetRequired();
    static BOOL ScheduleWeeklyReset();
    static BOOL PerformWeeklyReset();
    
    // Функции валидации
    static BOOL ValidateHWID(const std::wstring& hwid);
    static BOOL IsHWIDValid();
    static BOOL CheckHWIDIntegrity();
    
    // Функции логирования
    static void LogHWIDInfo();
    static void LogBindingStatus();
    static void LogResetStatus();
    
    // Функции безопасности
    static BOOL EncryptHWID(const std::wstring& hwid);
    static std::wstring DecryptHWID(const std::wstring& encryptedHWID);
    static BOOL VerifyHWIDSignature(const std::wstring& hwid);
};



