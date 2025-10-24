@echo off
setlocal

echo ========================================
echo AUTOTWEAK Ultimate Real - Upload to GitHub
echo Repository Name: optimization
echo ========================================

:: Check if git is installed
git --version >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] Git is not installed or not in PATH!
    echo Please install Git from: https://git-scm.com/download/win
    echo.
    echo After installing Git, run this script again.
    pause
    exit /b 1
)

echo [INFO] Git is installed. Version:
git --version

echo.
echo [INFO] Current directory: %CD%
echo.

:: Check if we're in a git repository
git status >nul 2>&1
if %errorlevel% neq 0 (
    echo [INFO] Initializing git repository...
    git init
    if %errorlevel% neq 0 (
        echo [ERROR] Failed to initialize git repository!
        pause
        exit /b 1
    )
    echo [SUCCESS] Git repository initialized.
) else (
    echo [INFO] Git repository already exists.
)

echo.
echo [INFO] Adding all files to git...
git add .
if %errorlevel% neq 0 (
    echo [ERROR] Failed to add files to git!
    pause
    exit /b 1
)

echo [SUCCESS] Files added to git.

echo.
echo [INFO] Checking git status...
git status

echo.
echo [INFO] Making initial commit...
git commit -m "Initial commit: AUTOTWEAK Ultimate Real - Advanced Windows System Optimization with Real Kernel Drivers"
if %errorlevel% neq 0 (
    echo [ERROR] Failed to make commit!
    pause
    exit /b 1
)

echo [SUCCESS] Initial commit created.

echo.
echo ========================================
echo NEXT STEPS:
echo ========================================
echo.
echo 1. Go to https://github.com and create a new repository:
echo    - Repository name: optimization
echo    - Description: Advanced Windows System Optimization with Real Kernel Drivers
echo    - Make it Public or Private (your choice)
echo    - DO NOT initialize with README, .gitignore, or license
echo.
echo 2. After creating the repository, run these commands:
echo.
echo    git remote add origin https://github.com/YOUR_USERNAME/optimization.git
echo    git branch -M main
echo    git push -u origin main
echo.
echo 3. Replace YOUR_USERNAME with your actual GitHub username.
echo.
echo ========================================
echo READY TO UPLOAD TO GITHUB!
echo ========================================
echo.
echo The repository is ready. Follow the steps above to upload to GitHub.
echo Repository name: optimization
echo.
echo Press any key to exit...
pause >nul
