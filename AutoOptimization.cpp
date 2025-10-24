#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <winioctl.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <winternl.h>
#include <winreg.h>
#include <winbase.h>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "psapi.lib")

// ВСЕ IOCTL КОДЫ ДЛЯ ВСЕХ ДРАЙВЕРОВ
#define IOCTL_SET_THREAD_PRIORITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_THREAD_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_THREAD_QUANTUM CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_INTERRUPT_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SET_DPC_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_USB_IMOD CTL_CODE(FILE_DEVICE_UNKNOWN, 0x805, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_MSI_MODE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x806, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NETWORK_ADAPTER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x807, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GPU_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x808, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x809, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_TIMER_RESOLUTION CTL_CODE(FILE_DEVICE_UNKNOWN, 0x80A, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_CONTROL_MMCSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x80B, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_CCD_POLICY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x80C, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_RESERVE_CPU_CORES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x80D, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для RealKernelOptimizer
#define IOCTL_SET_WIN32_PRIORITY_SEPARATION CTL_CODE(FILE_DEVICE_UNKNOWN, 0x900, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_MMCSS_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x901, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_HAGS_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x902, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_FSO_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x903, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_USB_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x904, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_TIMERS_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x905, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_SYSTEM_TIMER_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x906, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_DWM_CSRSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x907, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_INPUT_SERVICES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x908, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_C_STATES_ADVANCED CTL_CODE(FILE_DEVICE_UNKNOWN, 0x909, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_INTERRUPT_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x90A, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_DPC_AFFINITY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x90B, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_MSR_REGISTERS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x90C, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для NetworkOptimizer
#define IOCTL_OPTIMIZE_NETWORK_ADAPTER_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1300, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NDIS_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1301, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NETWORK_MMCSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1302, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_NETWORK_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1303, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для AudioOptimizer
#define IOCTL_OPTIMIZE_AUDIO_DRIVER_DRIVER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1400, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_MMCSS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1401, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1402, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_AUDIO_LATENCY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1403, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для InputOptimizer
#define IOCTL_OPTIMIZE_MOUSE_INPUT CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1500, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_KEYBOARD_INPUT CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1501, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_HID_DEVICES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1502, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_INPUT_INTERRUPTS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1503, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для SystemServicesOptimizer
#define IOCTL_OPTIMIZE_DWM_SERVICE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1600, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_CSRSS_SERVICE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1601, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_INPUT_SERVICE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1602, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_SYSTEM_PROCESSES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1603, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для BIOSOptimizer
#define IOCTL_OPTIMIZE_ACPI_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1700, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_CPU_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1701, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_RAM_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1702, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_POWER_SETTINGS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1703, METHOD_BUFFERED, FILE_ANY_ACCESS)

// IOCTL для GameModeOptimizer
#define IOCTL_ENABLE_GAME_MODE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_PERFORMANCE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_LATENCY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_OPTIMIZE_GAME_FRAMERATE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1803, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структуры данных для всех драйверов
typedef struct _THREAD_DATA {
    ULONG ProcessId;
    ULONG ThreadId;
    LONG Priority;
    ULONG_PTR Affinity;
    ULONG Quantum;
} THREAD_DATA, *PTHREAD_DATA;

typedef struct _NETWORK_ADAPTER_DATA {
    BOOL DisableInterruptModeration;
    BOOL DisablePowerManagement;
    BOOL EnableMSIMode;
    ULONG ReceiveBuffers;
    ULONG TransmitBuffers;
} NETWORK_ADAPTER_DATA, *PNETWORK_ADAPTER_DATA;

typedef struct _AUDIO_DRIVER_DATA {
    BOOL DisablePowerManagement;
    BOOL DisableAudioEnhancements;
    BOOL EnableExclusiveMode;
    ULONG BufferSize;
    ULONG SampleRate;
} AUDIO_DRIVER_DATA, *PAUDIO_DRIVER_DATA;

typedef struct _MOUSE_INPUT_DATA {
    BOOL DisablePowerManagement;
    BOOL DisableMouseAcceleration;
    ULONG PollingRate;
    ULONG DPI;
} MOUSE_INPUT_DATA, *PMOUSE_INPUT_DATA;

typedef struct _GAME_MODE_DATA {
    BOOL EnableGameMode;
    BOOL DisableGameBar;
    ULONG GameModePriority;
} GAME_MODE_DATA, *PGAME_MODE_DATA;

// Класс для автоскачивания и управления драйверами
class AutoOptimization {
private:
    std::vector<std::wstring> driverNames;
    std::vector<std::wstring> driverPaths;
    bool isAdminMode;

public:
    AutoOptimization() {
        isAdminMode = IsRunningAsAdmin();
        
        // Список всех драйверов
        driverNames = {
            L"UltimateKernelDriver",
            L"RealKernelOptimizer",
            L"HeteroSchedulerDriver",
            L"DPCTimerDriver",
            L"MemoryManagementDriver",
            L"PowerManagementDriver",
            L"MSROptimizer",
            L"DXGKRNLOptimizer",
            L"USBControllerOptimizer",
            L"StorPortOptimizer",
            L"NetworkOptimizer",
            L"AudioOptimizer",
            L"InputOptimizer",
            L"SystemServicesOptimizer",
            L"BIOSOptimizer",
            L"GameModeOptimizer",
            L"LLGREParameterAnalyzer"
        };

        // Пути к драйверам
        driverPaths = {
            L"bin\\x64\\Release\\UltimateKernelDriver.sys",
            L"bin\\x64\\Release\\RealKernelOptimizer.sys",
            L"bin\\x64\\Release\\HeteroSchedulerDriver.sys",
            L"bin\\x64\\Release\\DPCTimerDriver.sys",
            L"bin\\x64\\Release\\MemoryManagementDriver.sys",
            L"bin\\x64\\Release\\PowerManagementDriver.sys",
            L"bin\\x64\\Release\\MSROptimizer.sys",
            L"bin\\x64\\Release\\DXGKRNLOptimizer.sys",
            L"bin\\x64\\Release\\USBControllerOptimizer.sys",
            L"bin\\x64\\Release\\StorPortOptimizer.sys",
            L"bin\\x64\\Release\\NetworkOptimizer.sys",
            L"bin\\x64\\Release\\AudioOptimizer.sys",
            L"bin\\x64\\Release\\InputOptimizer.sys",
            L"bin\\x64\\Release\\SystemServicesOptimizer.sys",
            L"bin\\x64\\Release\\BIOSOptimizer.sys",
            L"bin\\x64\\Release\\GameModeOptimizer.sys",
            L"bin\\x64\\Release\\LLGREParameterAnalyzer.sys"
        };
    }

    // Проверка прав администратора
    bool IsRunningAsAdmin() {
        BOOL isAdmin = FALSE;
        PSID adminSID = NULL;
        SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
        
        if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
            DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminSID)) {
            CheckTokenMembership(NULL, adminSID, &isAdmin);
            FreeSid(adminSID);
        }
        
        return isAdmin == TRUE;
    }

    // Автоскачивание драйверов
    bool DownloadDrivers() {
        std::wcout << L"🔽 Автоскачивание драйверов..." << std::endl;
        
        // Создание директории для драйверов
        CreateDirectory(L"bin", NULL);
        CreateDirectory(L"bin\\x64", NULL);
        CreateDirectory(L"bin\\x64\\Release", NULL);
        
        // В реальном приложении здесь был бы код для скачивания драйверов
        // Для демонстрации просто проверяем существование файлов
        bool allDriversExist = true;
        for (size_t i = 0; i < driverPaths.size(); i++) {
            if (GetFileAttributes(driverPaths[i].c_str()) == INVALID_FILE_ATTRIBUTES) {
                std::wcout << L"❌ Драйвер не найден: " << driverNames[i] << std::endl;
                allDriversExist = false;
            } else {
                std::wcout << L"✅ Драйвер найден: " << driverNames[i] << std::endl;
            }
        }
        
        return allDriversExist;
    }

    // Установка драйвера
    bool InstallDriver(const std::wstring& driverName, const std::wstring& driverPath) {
        std::wcout << L"🔧 Установка драйвера: " << driverName << std::endl;
        
        // В реальном приложении здесь был бы код для установки драйвера
        // Используя sc.exe или Service Control Manager
        
        return true;
    }

    // Открытие драйвера
    HANDLE OpenDriver(const std::wstring& driverName) {
        std::wstring devicePath = L"\\\\.\\" + driverName;
        HANDLE hDevice = CreateFile(
            devicePath.c_str(),
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        );
        
        if (hDevice == INVALID_HANDLE_VALUE) {
            std::wcout << L"❌ Не удалось открыть драйвер: " << driverName << std::endl;
        } else {
            std::wcout << L"✅ Драйвер открыт: " << driverName << std::endl;
        }
        
        return hDevice;
    }

    // Применение всех оптимизаций
    bool ApplyAllOptimizations() {
        std::wcout << L"🚀 Применение всех оптимизаций..." << std::endl;
        
        if (!isAdminMode) {
            std::wcout << L"❌ Требуются права администратора!" << std::endl;
            return false;
        }
        
        bool success = true;
        
        // 1. Оптимизация сети
        success &= OptimizeNetwork();
        
        // 2. Оптимизация аудио
        success &= OptimizeAudio();
        
        // 3. Оптимизация ввода
        success &= OptimizeInput();
        
        // 4. Оптимизация системных служб
        success &= OptimizeSystemServices();
        
        // 5. Оптимизация BIOS
        success &= OptimizeBIOS();
        
        // 6. Включение игрового режима
        success &= EnableGameMode();
        
        return success;
    }

    // Оптимизация сети
    bool OptimizeNetwork() {
        std::wcout << L"🌐 Оптимизация сети..." << std::endl;
        
        HANDLE hDevice = OpenDriver(L"NetworkOptimizer");
        if (hDevice == INVALID_HANDLE_VALUE) return false;
        
        NETWORK_ADAPTER_DATA data = {0};
        data.DisableInterruptModeration = TRUE;
        data.DisablePowerManagement = TRUE;
        data.EnableMSIMode = TRUE;
        data.ReceiveBuffers = 2048;
        data.TransmitBuffers = 2048;
        
        DWORD bytesReturned;
        BOOL result = DeviceIoControl(hDevice, IOCTL_OPTIMIZE_NETWORK_ADAPTER_DRIVER,
            &data, sizeof(data), NULL, 0, &bytesReturned, NULL);
        
        CloseHandle(hDevice);
        return result;
    }

    // Оптимизация аудио
    bool OptimizeAudio() {
        std::wcout << L"🔊 Оптимизация аудио..." << std::endl;
        
        HANDLE hDevice = OpenDriver(L"AudioOptimizer");
        if (hDevice == INVALID_HANDLE_VALUE) return false;
        
        AUDIO_DRIVER_DATA data = {0};
        data.DisablePowerManagement = TRUE;
        data.DisableAudioEnhancements = TRUE;
        data.EnableExclusiveMode = TRUE;
        data.BufferSize = 128;
        data.SampleRate = 48000;
        
        DWORD bytesReturned;
        BOOL result = DeviceIoControl(hDevice, IOCTL_OPTIMIZE_AUDIO_DRIVER_DRIVER,
            &data, sizeof(data), NULL, 0, &bytesReturned, NULL);
        
        CloseHandle(hDevice);
        return result;
    }

    // Оптимизация ввода
    bool OptimizeInput() {
        std::wcout << L"🖱️ Оптимизация ввода..." << std::endl;
        
        HANDLE hDevice = OpenDriver(L"InputOptimizer");
        if (hDevice == INVALID_HANDLE_VALUE) return false;
        
        MOUSE_INPUT_DATA data = {0};
        data.DisablePowerManagement = TRUE;
        data.DisableMouseAcceleration = TRUE;
        data.PollingRate = 1000;
        data.DPI = 800;
        
        DWORD bytesReturned;
        BOOL result = DeviceIoControl(hDevice, IOCTL_OPTIMIZE_MOUSE_INPUT,
            &data, sizeof(data), NULL, 0, &bytesReturned, NULL);
        
        CloseHandle(hDevice);
        return result;
    }

    // Оптимизация системных служб
    bool OptimizeSystemServices() {
        std::wcout << L"⚙️ Оптимизация системных служб..." << std::endl;
        
        HANDLE hDevice = OpenDriver(L"SystemServicesOptimizer");
        if (hDevice == INVALID_HANDLE_VALUE) return false;
        
        // Оптимизация DWM службы
        DWORD bytesReturned;
        BOOL result = DeviceIoControl(hDevice, IOCTL_OPTIMIZE_DWM_SERVICE,
            NULL, 0, NULL, 0, &bytesReturned, NULL);
        
        CloseHandle(hDevice);
        return result;
    }

    // Оптимизация BIOS
    bool OptimizeBIOS() {
        std::wcout << L"🔧 Оптимизация BIOS..." << std::endl;
        
        HANDLE hDevice = OpenDriver(L"BIOSOptimizer");
        if (hDevice == INVALID_HANDLE_VALUE) return false;
        
        // Оптимизация ACPI настроек
        DWORD bytesReturned;
        BOOL result = DeviceIoControl(hDevice, IOCTL_OPTIMIZE_ACPI_SETTINGS,
            NULL, 0, NULL, 0, &bytesReturned, NULL);
        
        CloseHandle(hDevice);
        return result;
    }

    // Включение игрового режима
    bool EnableGameMode() {
        std::wcout << L"🎮 Включение игрового режима..." << std::endl;
        
        HANDLE hDevice = OpenDriver(L"GameModeOptimizer");
        if (hDevice == INVALID_HANDLE_VALUE) return false;
        
        GAME_MODE_DATA data = {0};
        data.EnableGameMode = TRUE;
        data.DisableGameBar = TRUE;
        data.GameModePriority = 6; // Высокий приоритет
        
        DWORD bytesReturned;
        BOOL result = DeviceIoControl(hDevice, IOCTL_ENABLE_GAME_MODE,
            &data, sizeof(data), NULL, 0, &bytesReturned, NULL);
        
        CloseHandle(hDevice);
        return result;
    }

    // Основной интерфейс программы
    void Run() {
        std::wcout << L"🚀 AUTOTWEAK Ultimate Real - AutoOptimization" << std::endl;
        std::wcout << L"================================================" << std::endl;
        
        if (!isAdminMode) {
            std::wcout << L"❌ Программа требует права администратора!" << std::endl;
            std::wcout << L"Запустите программу от имени администратора." << std::endl;
            return;
        }
        
        std::wcout << L"✅ Права администратора получены" << std::endl;
        
        // Автоскачивание драйверов
        if (!DownloadDrivers()) {
            std::wcout << L"❌ Не все драйверы найдены!" << std::endl;
            std::wcout << L"Убедитесь, что все драйверы собраны." << std::endl;
            return;
        }
        
        // Установка драйверов
        for (size_t i = 0; i < driverNames.size(); i++) {
            InstallDriver(driverNames[i], driverPaths[i]);
        }
        
        // Применение оптимизаций
        if (ApplyAllOptimizations()) {
            std::wcout << L"✅ Все оптимизации применены успешно!" << std::endl;
            std::wcout << L"🚀 Система оптимизирована для максимальной производительности!" << std::endl;
        } else {
            std::wcout << L"❌ Некоторые оптимизации не удалось применить!" << std::endl;
        }
        
        std::wcout << L"================================================" << std::endl;
        std::wcout << L"Нажмите любую клавишу для выхода..." << std::endl;
        std::cin.get();
    }
};

// Главная функция
int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::wcout.imbue(std::locale(""));
    
    AutoOptimization optimizer;
    optimizer.Run();
    
    return 0;
}
