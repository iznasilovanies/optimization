@echo off
setlocal

echo ========================================
echo AUTOTWEAK Ultimate Real - Setup Git and Upload
echo Repository: https://github.com/iznasilovanies/optimization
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
echo [INFO] Setting up Git configuration...
echo.

:: Set up Git configuration
echo [INFO] Setting user name...
git config --global user.name "AUTOTWEAK Developer"

echo [INFO] Setting user email...
git config --global user.email "autotweak@example.com"

echo [INFO] Git configuration set successfully!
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
echo [INFO] Making initial commit...
git commit -m "Initial commit: AUTOTWEAK Ultimate Real - Advanced Windows System Optimization with Real Kernel Drivers"
if %errorlevel% neq 0 (
    echo [ERROR] Failed to make commit!
    pause
    exit /b 1
)

echo [SUCCESS] Initial commit created.

echo.
echo [INFO] Adding remote repository...
git remote add origin https://github.com/iznasilovanies/optimization.git
if %errorlevel% neq 0 (
    echo [WARNING] Remote repository might already exist. Continuing...
)

echo [SUCCESS] Remote repository added.

echo.
echo [INFO] Setting main branch...
git branch -M main

echo [SUCCESS] Main branch set.

echo.
echo [INFO] Uploading to GitHub...
git push -u origin main
if %errorlevel% neq 0 (
    echo [ERROR] Failed to upload to GitHub!
    echo.
    echo Possible solutions:
    echo 1. Check your internet connection
    echo 2. Verify repository URL: https://github.com/iznasilovanies/optimization
    echo 3. Make sure you have write access to the repository
    echo 4. Try running: git push -u origin main --force
    echo.
    pause
    exit /b 1
)

echo [SUCCESS] Project uploaded to GitHub successfully!

echo.
echo ========================================
echo SUCCESS! PROJECT UPLOADED TO GITHUB!
echo ========================================
echo.
echo Repository URL: https://github.com/iznasilovanies/optimization
echo.
echo Your project is now available on GitHub!
echo.
echo Press any key to exit...
pause >nul
