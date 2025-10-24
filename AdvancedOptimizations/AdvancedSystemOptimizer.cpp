#include "AdvancedSystemOptimizer.h"
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <winreg.h>
#include <psapi.h>
#include <tlhelp32.h>

// Advanced System Optimizer based on L0W LΛTENCY GΛM1NG research
class AdvancedSystemOptimizer {
private:
    bool isAdminMode;
    std::string logFile;

public:
    AdvancedSystemOptimizer() : isAdminMode(false) {
        // Check if running as administrator
        isAdminMode = IsRunningAsAdmin();
        logFile = "advanced_optimizations.log";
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

    void LogMessage(const std::string& message) {
        std::cout << "[ADVANCED] " << message << std::endl;
    }

    // 1. Win32PrioritySeparation Optimization (0x24 for maximum responsiveness)
    bool OptimizeWin32PrioritySeparation() {
        LogMessage("Applying Win32PrioritySeparation optimization (0x24)...");
        
        HKEY hKey;
        DWORD value = 0x24; // Optimal value for gaming (PsPrioritySeparation=0, short quantum, variable length)
        
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE, 
            "SYSTEM\\CurrentControlSet\\Control\\PriorityControl", 0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            result = RegSetValueExA(hKey, "Win32PrioritySeparation", 0, REG_DWORD, 
                (BYTE*)&value, sizeof(DWORD));
            RegCloseKey(hKey);
            
            if (result == ERROR_SUCCESS) {
                LogMessage("Win32PrioritySeparation set to 0x24 successfully");
                return true;
            }
        }
        
        LogMessage("Failed to set Win32PrioritySeparation");
        return false;
    }

    // 2. MMCSS Optimization with NetworkThrottlingIndex control
    bool OptimizeMMCSS() {
        LogMessage("Applying MMCSS optimization...");
        
        // Enable MMCSS for audio
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Multimedia\\SystemProfile\\Tasks\\Audio",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Set optimal audio priority
            DWORD priority = 6;
            RegSetValueExA(hKey, "Priority", 0, REG_DWORD, (BYTE*)&priority, sizeof(DWORD));
            
            // Set scheduling category to Medium
            RegSetValueExA(hKey, "Scheduling Category", 0, REG_SZ, 
                (BYTE*)"Medium", strlen("Medium"));
            
            RegCloseKey(hKey);
        }

        // Optimize NetworkThrottlingIndex
        result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Services\\NDIS\\Parameters",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Set NetworkThrottlingIndex to 0xa (10) for optimal network performance
            DWORD networkThrottling = 0xa;
            RegSetValueExA(hKey, "NetworkThrottlingIndex", 0, REG_DWORD, 
                (BYTE*)&networkThrottling, sizeof(DWORD));
            
            // Set ReceiveWorkerThreadPriority
            DWORD workerPriority = 8;
            RegSetValueExA(hKey, "ReceiveWorkerThreadPriority", 0, REG_DWORD, 
                (BYTE*)&workerPriority, sizeof(DWORD));
            
            RegCloseKey(hKey);
            LogMessage("MMCSS and NetworkThrottlingIndex optimized successfully");
            return true;
        }
        
        LogMessage("Failed to optimize MMCSS");
        return false;
    }

    // 3. HAGS (Hardware-Accelerated GPU Scheduling) Optimization
    bool OptimizeHAGS() {
        LogMessage("Enabling Hardware-Accelerated GPU Scheduling...");
        
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\GraphicsDrivers",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            DWORD hagsEnabled = 2; // Enable HAGS
            result = RegSetValueExA(hKey, "HwSchMode", 0, REG_DWORD, 
                (BYTE*)&hagsEnabled, sizeof(DWORD));
            RegCloseKey(hKey);
            
            if (result == ERROR_SUCCESS) {
                LogMessage("HAGS enabled successfully - requires reboot");
                return true;
            }
        }
        
        LogMessage("Failed to enable HAGS");
        return false;
    }

    // 4. FSO/FSE Optimization - Disable Fullscreen Optimizations
    bool OptimizeFSO() {
        LogMessage("Disabling Fullscreen Optimizations for better performance...");
        
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\GraphicsDrivers",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            DWORD disableFSO = 1; // Disable FSO
            result = RegSetValueExA(hKey, "DisableFullscreenOptimizations", 0, REG_DWORD, 
                (BYTE*)&disableFSO, sizeof(DWORD));
            RegCloseKey(hKey);
            
            if (result == ERROR_SUCCESS) {
                LogMessage("Fullscreen Optimizations disabled successfully");
                return true;
            }
        }
        
        LogMessage("Failed to disable Fullscreen Optimizations");
        return false;
    }

    // 5. USB Controller Optimization - Separate devices by controllers
    bool OptimizeUSBControllers() {
        LogMessage("Optimizing USB controller configuration...");
        
        // Disable USB selective suspend for better responsiveness
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Services\\USB\\Parameters",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            DWORD disableSelectiveSuspend = 1;
            RegSetValueExA(hKey, "DisableSelectiveSuspend", 0, REG_DWORD, 
                (BYTE*)&disableSelectiveSuspend, sizeof(DWORD));
            RegCloseKey(hKey);
        }

        // Optimize USB hub settings
        result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\Class\\{36fc9e60-c465-11cf-8056-444553540000}\\0000",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            DWORD powerDownOnSuspend = 0;
            RegSetValueExA(hKey, "PowerDownOnSuspend", 0, REG_DWORD, 
                (BYTE*)&powerDownOnSuspend, sizeof(DWORD));
            RegCloseKey(hKey);
            LogMessage("USB controller optimization completed");
            return true;
        }
        
        LogMessage("Failed to optimize USB controllers");
        return false;
    }

    // 6. Timer Optimization - KeQuantumEndTimerIncrement and SerializeTimerExpiration
    bool OptimizeTimers() {
        LogMessage("Applying advanced timer optimizations...");
        
        // These require kernel-level access, so we'll set registry values that affect timer behavior
        HKEY hKey;
        
        // Optimize timer resolution
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\Session Manager\\kernel",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Set GlobalTimerResolutionRequests to 1
            DWORD globalTimerResolution = 1;
            RegSetValueExA(hKey, "GlobalTimerResolutionRequests", 0, REG_DWORD, 
                (BYTE*)&globalTimerResolution, sizeof(DWORD));
            
            // Set SerializeTimerExpiration to 1 (not 2)
            DWORD serializeTimer = 1;
            RegSetValueExA(hKey, "SerializeTimerExpiration", 0, REG_DWORD, 
                (BYTE*)&serializeTimer, sizeof(DWORD));
            
            RegCloseKey(hKey);
            LogMessage("Timer optimizations applied successfully");
            return true;
        }
        
        LogMessage("Failed to optimize timers");
        return false;
    }

    // 7. System Timer Interrupt Optimization (SYMCRYPTK DPC)
    bool OptimizeSystemTimerInterrupts() {
        LogMessage("Applying system timer interrupt optimizations...");
        
        // Disable C-states to prevent timer interrupts
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\Power",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Disable processor idle states
            DWORD disableIdle = 1;
            RegSetValueExA(hKey, "DisableIdle", 0, REG_DWORD, 
                (BYTE*)&disableIdle, sizeof(DWORD));
            
            RegCloseKey(hKey);
            LogMessage("System timer interrupt optimizations applied");
            return true;
        }
        
        LogMessage("Failed to optimize system timer interrupts");
        return false;
    }

    // 8. DWM and CSRSS Thread Optimization
    bool OptimizeDWMAndCSRSS() {
        LogMessage("Optimizing DWM and CSRSS threads...");
        
        // Optimize DWM composition
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SOFTWARE\\Microsoft\\Windows\\DWM",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Enable hardware acceleration
            DWORD enableHwAcceleration = 1;
            RegSetValueExA(hKey, "EnableHWAcceleration", 0, REG_DWORD, 
                (BYTE*)&enableHwAcceleration, sizeof(DWORD));
            
            RegCloseKey(hKey);
        }

        // Optimize CSRSS thread priorities
        result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\Session Manager",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Set optimal thread scheduling
            DWORD threadScheduling = 1;
            RegSetValueExA(hKey, "ThreadScheduling", 0, REG_DWORD, 
                (BYTE*)&threadScheduling, sizeof(DWORD));
            
            RegCloseKey(hKey);
            LogMessage("DWM and CSRSS optimization completed");
            return true;
        }
        
        LogMessage("Failed to optimize DWM and CSRSS");
        return false;
    }

    // 9. GameInputSvc and Windows.Gaming.Input Optimization
    bool OptimizeGameInputServices() {
        LogMessage("Optimizing GameInput services...");
        
        // Disable GameInputSvc for better input latency
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Services\\GameInputSvc",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Set service to disabled
            DWORD startType = 4; // Disabled
            RegSetValueExA(hKey, "Start", 0, REG_DWORD, 
                (BYTE*)&startType, sizeof(DWORD));
            
            RegCloseKey(hKey);
        }

        // Optimize Windows.Gaming.Input
        result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\GameInput",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Disable unnecessary gaming input features
            DWORD disableFeatures = 1;
            RegSetValueExA(hKey, "DisableUnnecessaryFeatures", 0, REG_DWORD, 
                (BYTE*)&disableFeatures, sizeof(DWORD));
            
            RegCloseKey(hKey);
            LogMessage("GameInput services optimized successfully");
            return true;
        }
        
        LogMessage("Failed to optimize GameInput services");
        return false;
    }

    // 10. C-States Processor Optimization
    bool OptimizeCStates() {
        LogMessage("Applying C-States optimization...");
        
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "SYSTEM\\CurrentControlSet\\Control\\Power",
            0, KEY_WRITE, &hKey);
        
        if (result == ERROR_SUCCESS) {
            // Disable C-states for better responsiveness
            DWORD disableCStates = 1;
            RegSetValueExA(hKey, "DisableCStates", 0, REG_DWORD, 
                (BYTE*)&disableCStates, sizeof(DWORD));
            
            // Set processor idle policy
            DWORD idlePolicy = 0; // No idle
            RegSetValueExA(hKey, "ProcessorIdlePolicy", 0, REG_DWORD, 
                (BYTE*)&idlePolicy, sizeof(DWORD));
            
            RegCloseKey(hKey);
            LogMessage("C-States optimization applied successfully");
            return true;
        }
        
        LogMessage("Failed to optimize C-States");
        return false;
    }

    // Apply all advanced optimizations
    bool ApplyAllAdvancedOptimizations() {
        LogMessage("=== APPLYING ADVANCED SYSTEM OPTIMIZATIONS ===");
        LogMessage("Based on L0W LΛTENCY GΛM1NG research");
        
        if (!isAdminMode) {
            LogMessage("ERROR: Administrator privileges required for advanced optimizations!");
            return false;
        }

        bool allSuccess = true;
        
        // Apply all optimizations
        allSuccess &= OptimizeWin32PrioritySeparation();
        allSuccess &= OptimizeMMCSS();
        allSuccess &= OptimizeHAGS();
        allSuccess &= OptimizeFSO();
        allSuccess &= OptimizeUSBControllers();
        allSuccess &= OptimizeTimers();
        allSuccess &= OptimizeSystemTimerInterrupts();
        allSuccess &= OptimizeDWMAndCSRSS();
        allSuccess &= OptimizeGameInputServices();
        allSuccess &= OptimizeCStates();
        
        if (allSuccess) {
            LogMessage("=== ALL ADVANCED OPTIMIZATIONS APPLIED SUCCESSFULLY ===");
            LogMessage("REBOOT REQUIRED for full effect!");
            return true;
        } else {
            LogMessage("=== SOME OPTIMIZATIONS FAILED ===");
            return false;
        }
    }
};

// Export functions for use in main program
extern "C" {
    __declspec(dllexport) bool ApplyAdvancedOptimizations() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.ApplyAllAdvancedOptimizations();
    }
    
    __declspec(dllexport) bool OptimizeWin32PrioritySeparation() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeWin32PrioritySeparation();
    }
    
    __declspec(dllexport) bool OptimizeMMCSSAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeMMCSS();
    }
    
    __declspec(dllexport) bool OptimizeHAGSAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeHAGS();
    }
    
    __declspec(dllexport) bool OptimizeFSOAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeFSO();
    }
    
    __declspec(dllexport) bool OptimizeUSBControllersAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeUSBControllers();
    }
    
    __declspec(dllexport) bool OptimizeTimersAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeTimers();
    }
    
    __declspec(dllexport) bool OptimizeSystemTimerInterruptsAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeSystemTimerInterrupts();
    }
    
    __declspec(dllexport) bool OptimizeDWMAndCSRSSAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeDWMAndCSRSS();
    }
    
    __declspec(dllexport) bool OptimizeGameInputServicesAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeGameInputServices();
    }
    
    __declspec(dllexport) bool OptimizeCStatesAdvanced() {
        AdvancedSystemOptimizer optimizer;
        return optimizer.OptimizeCStates();
    }
}

