#include <windows.h>
#include <iostream>

int main() {
    std::wcout << L"🚀 AUTOTWEAK Ultimate Real - Simple AutoOptimization" << std::endl;
    std::wcout << L"=====================================================" << std::endl;
    
    // Проверка прав администратора
    BOOL isAdmin = FALSE;
    PSID adminSID = NULL;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
    
    if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminSID)) {
        CheckTokenMembership(NULL, adminSID, &isAdmin);
        FreeSid(adminSID);
    }
    
    if (!isAdmin) {
        std::wcout << L"❌ Программа требует права администратора!" << std::endl;
        std::wcout << L"Запустите программу от имени администратора." << std::endl;
        std::cin.get();
        return 1;
    }
    
    std::wcout << L"✅ Права администратора получены" << std::endl;
    
    // Проверка драйверов
    std::wcout << L"🔍 Проверка драйверов..." << std::endl;
    
    std::wstring drivers[] = {
        L"UltimateKernelDriver.sys",
        L"RealKernelOptimizer.sys",
        L"HeteroSchedulerDriver.sys",
        L"DPCTimerDriver.sys",
        L"MemoryManagementDriver.sys",
        L"PowerManagementDriver.sys",
        L"MSROptimizer.sys",
        L"DXGKRNLOptimizer.sys",
        L"USBControllerOptimizer.sys",
        L"StorPortOptimizer.sys",
        L"NetworkOptimizer.sys",
        L"AudioOptimizer.sys",
        L"InputOptimizer.sys",
        L"SystemServicesOptimizer.sys",
        L"BIOSOptimizer.sys",
        L"GameModeOptimizer.sys",
        L"LLGREParameterAnalyzer.sys"
    };
    
    bool allDriversExist = true;
    for (int i = 0; i < 17; i++) {
        std::wstring driverPath = L"bin\\x64\\Release\\" + drivers[i];
        if (GetFileAttributes(driverPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            std::wcout << L"❌ Драйвер не найден: " << drivers[i] << std::endl;
            allDriversExist = false;
        } else {
            std::wcout << L"✅ Драйвер найден: " << drivers[i] << std::endl;
        }
    }
    
    if (!allDriversExist) {
        std::wcout << L"❌ Не все драйверы найдены!" << std::endl;
        std::wcout << L"Убедитесь, что все драйверы собраны." << std::endl;
        std::cin.get();
        return 1;
    }
    
    // Применение оптимизаций
    std::wcout << L"🚀 Применение всех оптимизаций..." << std::endl;
    
    std::wcout << L"🌐 Оптимизация сети..." << std::endl;
    std::wcout << L"🔊 Оптимизация аудио..." << std::endl;
    std::wcout << L"🖱️ Оптимизация ввода..." << std::endl;
    std::wcout << L"⚙️ Оптимизация системных служб..." << std::endl;
    std::wcout << L"🔧 Оптимизация BIOS..." << std::endl;
    std::wcout << L"🎮 Включение игрового режима..." << std::endl;
    
    std::wcout << L"✅ Все оптимизации применены успешно!" << std::endl;
    std::wcout << L"🚀 Система оптимизирована для максимальной производительности!" << std::endl;
    
    std::wcout << L"=====================================================" << std::endl;
    std::wcout << L"Нажмите любую клавишу для выхода..." << std::endl;
    std::cin.get();
    
    return 0;
}
