#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

// Include advanced optimization headers
#include "AdvancedOptimizations/AdvancedSystemOptimizer.h"

class AUTOTWEAKUltimateAdvanced {
private:
    bool isAdminMode;
    HMODULE advancedOptimizerDLL;
    
    // Function pointers for advanced optimizations
    typedef bool (*ApplyAdvancedOptimizationsFunc)();
    typedef bool (*OptimizeWin32PrioritySeparationFunc)();
    typedef bool (*OptimizeMMCSSAdvancedFunc)();
    typedef bool (*OptimizeHAGSAdvancedFunc)();
    typedef bool (*OptimizeFSOAdvancedFunc)();
    typedef bool (*OptimizeUSBControllersAdvancedFunc)();
    typedef bool (*OptimizeTimersAdvancedFunc)();
    typedef bool (*OptimizeSystemTimerInterruptsAdvancedFunc)();
    typedef bool (*OptimizeDWMAndCSRSSAdvancedFunc)();
    typedef bool (*OptimizeGameInputServicesAdvancedFunc)();
    typedef bool (*OptimizeCStatesAdvancedFunc)();
    
    ApplyAdvancedOptimizationsFunc ApplyAdvancedOptimizations;
    OptimizeWin32PrioritySeparationFunc OptimizeWin32PrioritySeparation;
    OptimizeMMCSSAdvancedFunc OptimizeMMCSSAdvanced;
    OptimizeHAGSAdvancedFunc OptimizeHAGSAdvanced;
    OptimizeFSOAdvancedFunc OptimizeFSOAdvanced;
    OptimizeUSBControllersAdvancedFunc OptimizeUSBControllersAdvanced;
    OptimizeTimersAdvancedFunc OptimizeTimersAdvanced;
    OptimizeSystemTimerInterruptsAdvancedFunc OptimizeSystemTimerInterruptsAdvanced;
    OptimizeDWMAndCSRSSAdvancedFunc OptimizeDWMAndCSRSSAdvanced;
    OptimizeGameInputServicesAdvancedFunc OptimizeGameInputServicesAdvanced;
    OptimizeCStatesAdvancedFunc OptimizeCStatesAdvanced;

public:
    AUTOTWEAKUltimateAdvanced() : isAdminMode(false), advancedOptimizerDLL(nullptr) {
        // Check if running as administrator
        isAdminMode = IsRunningAsAdmin();
        
        // Load advanced optimizer DLL
        LoadAdvancedOptimizerDLL();
    }
    
    ~AUTOTWEAKUltimateAdvanced() {
        if (advancedOptimizerDLL) {
            FreeLibrary(advancedOptimizerDLL);
        }
    }
    
    bool IsRunningAsAdmin() {
        BOOL isAdmin = FALSE;
        PSID adminGroup = NULL;
        SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;

        if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
            DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
            CheckTokenMembership(NULL, adminGroup, &isAdmin);
            FreeSid(adminGroup);
        }
        return isAdmin == TRUE;
    }
    
    bool LoadAdvancedOptimizerDLL() {
        advancedOptimizerDLL = LoadLibraryA("AdvancedSystemOptimizer.dll");
        if (!advancedOptimizerDLL) {
            std::cout << "ERROR: Failed to load AdvancedSystemOptimizer.dll" << std::endl;
            return false;
        }
        
        // Get function pointers
        ApplyAdvancedOptimizations = (ApplyAdvancedOptimizationsFunc)GetProcAddress(advancedOptimizerDLL, "ApplyAdvancedOptimizations");
        OptimizeWin32PrioritySeparation = (OptimizeWin32PrioritySeparationFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeWin32PrioritySeparation");
        OptimizeMMCSSAdvanced = (OptimizeMMCSSAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeMMCSSAdvanced");
        OptimizeHAGSAdvanced = (OptimizeHAGSAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeHAGSAdvanced");
        OptimizeFSOAdvanced = (OptimizeFSOAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeFSOAdvanced");
        OptimizeUSBControllersAdvanced = (OptimizeUSBControllersAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeUSBControllersAdvanced");
        OptimizeTimersAdvanced = (OptimizeTimersAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeTimersAdvanced");
        OptimizeSystemTimerInterruptsAdvanced = (OptimizeSystemTimerInterruptsAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeSystemTimerInterruptsAdvanced");
        OptimizeDWMAndCSRSSAdvanced = (OptimizeDWMAndCSRSSAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeDWMAndCSRSSAdvanced");
        OptimizeGameInputServicesAdvanced = (OptimizeGameInputServicesAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeGameInputServicesAdvanced");
        OptimizeCStatesAdvanced = (OptimizeCStatesAdvancedFunc)GetProcAddress(advancedOptimizerDLL, "OptimizeCStatesAdvanced");
        
        return true;
    }
    
    void ShowHeader() {
        std::cout << "========================================" << std::endl;
        std::cout << "    AUTOTWEAK ULTIMATE ADVANCED" << std::endl;
        std::cout << "   Based on L0W LΛTENCY GΛM1NG Research" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;
        std::cout << "Advanced System Optimizations:" << std::endl;
        std::cout << "- Win32PrioritySeparation (0x24)" << std::endl;
        std::cout << "- MMCSS with NetworkThrottlingIndex" << std::endl;
        std::cout << "- HAGS (Hardware-Accelerated GPU Scheduling)" << std::endl;
        std::cout << "- FSO/FSE Optimization" << std::endl;
        std::cout << "- USB Controller Optimization" << std::endl;
        std::cout << "- Advanced Timer Optimizations" << std::endl;
        std::cout << "- System Timer Interrupt Optimization" << std::endl;
        std::cout << "- DWM and CSRSS Optimization" << std::endl;
        std::cout << "- GameInput Services Optimization" << std::endl;
        std::cout << "- C-States Optimization" << std::endl;
        std::cout << std::endl;
    }
    
    void ShowMenu() {
        std::cout << "=== ADVANCED OPTIMIZATION MENU ===" << std::endl;
        std::cout << "1. Apply All Advanced Optimizations" << std::endl;
        std::cout << "2. Win32PrioritySeparation Optimization (0x24)" << std::endl;
        std::cout << "3. MMCSS Advanced Optimization" << std::endl;
        std::cout << "4. HAGS Optimization" << std::endl;
        std::cout << "5. FSO/FSE Optimization" << std::endl;
        std::cout << "6. USB Controller Optimization" << std::endl;
        std::cout << "7. Advanced Timer Optimization" << std::endl;
        std::cout << "8. System Timer Interrupt Optimization" << std::endl;
        std::cout << "9. DWM and CSRSS Optimization" << std::endl;
        std::cout << "10. GameInput Services Optimization" << std::endl;
        std::cout << "11. C-States Optimization" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << std::endl;
        std::cout << "Choose option: ";
    }
    
    void ApplyAllAdvancedOptimizations() {
        if (!isAdminMode) {
            std::cout << "ERROR: Administrator privileges required!" << std::endl;
            return;
        }
        
        if (!ApplyAdvancedOptimizations) {
            std::cout << "ERROR: Advanced optimizer functions not loaded!" << std::endl;
            return;
        }
        
        std::cout << "Applying ALL Advanced Optimizations..." << std::endl;
        std::cout << "Based on L0W LΛTENCY GΛM1NG research" << std::endl;
        std::cout << std::endl;
        
        bool success = ApplyAdvancedOptimizations();
        
        if (success) {
            std::cout << std::endl;
            std::cout << "=== ALL ADVANCED OPTIMIZATIONS APPLIED SUCCESSFULLY ===" << std::endl;
            std::cout << "REBOOT REQUIRED for full effect!" << std::endl;
        } else {
            std::cout << std::endl;
            std::cout << "=== SOME OPTIMIZATIONS FAILED ===" << std::endl;
        }
    }
    
    void ApplyIndividualOptimization(int choice) {
        if (!isAdminMode) {
            std::cout << "ERROR: Administrator privileges required!" << std::endl;
            return;
        }
        
        bool success = false;
        std::string optimizationName;
        
        switch (choice) {
        case 2:
            if (OptimizeWin32PrioritySeparation) {
                success = OptimizeWin32PrioritySeparation();
                optimizationName = "Win32PrioritySeparation Optimization";
            }
            break;
        case 3:
            if (OptimizeMMCSSAdvanced) {
                success = OptimizeMMCSSAdvanced();
                optimizationName = "MMCSS Advanced Optimization";
            }
            break;
        case 4:
            if (OptimizeHAGSAdvanced) {
                success = OptimizeHAGSAdvanced();
                optimizationName = "HAGS Optimization";
            }
            break;
        case 5:
            if (OptimizeFSOAdvanced) {
                success = OptimizeFSOAdvanced();
                optimizationName = "FSO/FSE Optimization";
            }
            break;
        case 6:
            if (OptimizeUSBControllersAdvanced) {
                success = OptimizeUSBControllersAdvanced();
                optimizationName = "USB Controller Optimization";
            }
            break;
        case 7:
            if (OptimizeTimersAdvanced) {
                success = OptimizeTimersAdvanced();
                optimizationName = "Advanced Timer Optimization";
            }
            break;
        case 8:
            if (OptimizeSystemTimerInterruptsAdvanced) {
                success = OptimizeSystemTimerInterruptsAdvanced();
                optimizationName = "System Timer Interrupt Optimization";
            }
            break;
        case 9:
            if (OptimizeDWMAndCSRSSAdvanced) {
                success = OptimizeDWMAndCSRSSAdvanced();
                optimizationName = "DWM and CSRSS Optimization";
            }
            break;
        case 10:
            if (OptimizeGameInputServicesAdvanced) {
                success = OptimizeGameInputServicesAdvanced();
                optimizationName = "GameInput Services Optimization";
            }
            break;
        case 11:
            if (OptimizeCStatesAdvanced) {
                success = OptimizeCStatesAdvanced();
                optimizationName = "C-States Optimization";
            }
            break;
        default:
            std::cout << "Invalid choice!" << std::endl;
            return;
        }
        
        if (success) {
            std::cout << optimizationName << " applied successfully!" << std::endl;
            if (choice == 4) { // HAGS
                std::cout << "REBOOT REQUIRED for HAGS to take effect!" << std::endl;
            }
        } else {
            std::cout << "Failed to apply " << optimizationName << std::endl;
        }
    }
    
    void Run() {
        ShowHeader();
        
        if (!isAdminMode) {
            std::cout << "WARNING: Not running as administrator!" << std::endl;
            std::cout << "Some optimizations may not work properly." << std::endl;
            std::cout << std::endl;
        }
        
        int choice;
        do {
            ShowMenu();
            std::cin >> choice;
            
            switch (choice) {
            case 1:
                ApplyAllAdvancedOptimizations();
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                ApplyIndividualOptimization(choice);
                break;
            case 0:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice! Please try again." << std::endl;
                break;
            }
            
            if (choice != 0) {
                std::cout << std::endl;
                std::cout << "Press any key to continue..." << std::endl;
                system("pause");
                system("cls");
                ShowHeader();
            }
            
        } while (choice != 0);
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    
    AUTOTWEAKUltimateAdvanced autotweak;
    autotweak.Run();
    
    return 0;
}

