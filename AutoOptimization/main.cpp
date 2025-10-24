#include <windows.h>
#include <iostream>
#include <string>
#include <shellapi.h>
#include <shlobj.h>
#include "AutoOptimizer.h"
#include "../SystemAnalysis/SystemAnalyzer.h"

int main() {
    // Устанавливаем кодировку для корректного отображения русского текста
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    std::wcout << L"=== AUTOTWEAK ULTIMATE AUTO-OPTIMIZATION ===" << std::endl;
    std::wcout << L"Автоматическая оптимизация системы для максимальной производительности" << std::endl;
    std::wcout << L"=============================================" << std::endl;
    
    // Проверяем права администратора
    if (!IsUserAnAdmin()) {
        std::wcout << L"ОШИБКА: Требуются права администратора для выполнения оптимизации!" << std::endl;
        std::wcout << L"Запустите программу от имени администратора." << std::endl;
        system("pause");
        return 1;
    }
    
    std::wcout << L"Права администратора подтверждены." << std::endl;
    
    // Выполняем автооптимизацию
    std::wcout << L"Начинаем процесс автооптимизации..." << std::endl;
    
    BOOL success = AutoOptimizer::PerformAutoOptimization();
    
    if (success) {
        std::wcout << L"✅ АВТООПТИМИЗАЦИЯ ЗАВЕРШЕНА УСПЕШНО!" << std::endl;
        AutoOptimizer::ShowOptimizationResults();
        
        // Показываем детали оптимизации
        SYSTEM_INFO_EXTENDED systemInfo = SystemAnalyzer::AnalyzeSystem();
        OPTIMIZATION_PROFILE profile = SystemAnalyzer::GetOptimalProfile(systemInfo);
        
        std::wcout << L"\n=== ДЕТАЛИ ОПТИМИЗАЦИИ ===" << std::endl;
        std::wcout << L"Профиль: " << profile.profileName << std::endl;
        std::wcout << L"Приоритет потоков: " << profile.threadPriority << std::endl;
        std::wcout << L"Маска привязки: 0x" << std::hex << profile.affinityMask << std::dec << std::endl;
        std::wcout << L"Квант времени: " << profile.quantumUnit << std::endl;
        std::wcout << L"Количество CCD: " << profile.ccdCount << std::endl;
        std::wcout << L"Резервные ядра: " << profile.reservedCores << std::endl;
        std::wcout << L"Отключить idle: " << (profile.disableIdle ? L"Да" : L"Нет") << std::endl;
        std::wcout << L"Приоритет MMCSS: " << profile.mmcssPriority << std::endl;
        std::wcout << L"Приоритет аудио: " << profile.audioPriority << std::endl;
        std::wcout << L"Оптимизация USB: " << profile.usbOptimization << std::endl;
        std::wcout << L"Оптимизация сети: " << profile.networkOptimization << std::endl;
        std::wcout << L"Оптимизация GPU: " << profile.gpuOptimization << std::endl;
        std::wcout << L"Оптимизация диска: " << profile.diskOptimization << std::endl;
        std::wcout << L"Kernel оптимизации: " << (profile.enableKernelOptimizations ? L"Включены" : L"Отключены") << std::endl;
        std::wcout << L"Скрытый режим: " << (profile.enableStealthMode ? L"Включен" : L"Отключен") << std::endl;
        std::wcout << L"========================" << std::endl;
        
        std::wcout << L"\n🎯 Система оптимизирована для максимальной производительности!" << std::endl;
        std::wcout << L"📊 Отчет сохранен в файл: optimization_report.txt" << std::endl;
        
    } else {
        std::wcout << L"❌ ОШИБКА: Автооптимизация не удалась!" << std::endl;
        std::wcout << L"Проверьте логи для получения подробной информации." << std::endl;
    }
    
    std::wcout << L"\nНажмите любую клавишу для выхода..." << std::endl;
    system("pause");
    
    return success ? 0 : 1;
}
