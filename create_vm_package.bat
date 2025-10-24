@echo off
setlocal

echo ========================================
echo AUTOTWEAK Ultimate Real - VM Package Creator
echo Creating package for Virtual Machine transfer
echo ========================================

:: Create VM package directory
if not exist "VM_Package" mkdir "VM_Package"

:: Copy main files
echo Copying AutoOptimization.exe...
copy "bin\x64\Release\AutoOptimization.exe" "VM_Package\AutoOptimization.exe"

echo Copying RealSystemOptimizer.dll...
copy "bin\x64\Release\RealSystemOptimizer.dll" "VM_Package\RealSystemOptimizer.dll"

:: Create README for VM
echo Creating README for VM...
echo # AUTOTWEAK Ultimate Real - VM Package > "VM_Package\README.txt"
echo. >> "VM_Package\README.txt"
echo Files included: >> "VM_Package\README.txt"
echo - AutoOptimization.exe (Main program) >> "VM_Package\README.txt"
echo - RealSystemOptimizer.dll (Optimization functions) >> "VM_Package\README.txt"
echo. >> "VM_Package\README.txt"
echo Instructions: >> "VM_Package\README.txt"
echo 1. Run AutoOptimization.exe as Administrator >> "VM_Package\README.txt"
echo 2. The program will check admin rights >> "VM_Package\README.txt"
echo 3. The program will check for drivers >> "VM_Package\README.txt"
echo 4. The program will apply all optimizations >> "VM_Package\README.txt"
echo. >> "VM_Package\README.txt"
echo Requirements: >> "VM_Package\README.txt"
echo - Windows 10/11 >> "VM_Package\README.txt"
echo - Administrator rights >> "VM_Package\README.txt"
echo - Visual C++ Redistributable >> "VM_Package\README.txt"
echo - Antivirus disabled >> "VM_Package\README.txt"

echo ========================================
echo VM Package created successfully!
echo ========================================
echo.
echo Package location: VM_Package\
echo Files included:
echo - AutoOptimization.exe
echo - RealSystemOptimizer.dll
echo - README.txt
echo.
echo You can now copy the VM_Package folder to your virtual machine.
echo ========================================
pause
