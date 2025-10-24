@echo off
setlocal

echo ========================================
echo AUTOTWEAK Ultimate Real - Build USB Controller Optimizer
echo ========================================

:: Check for Administrator privileges
openfiles >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] This script must be run as Administrator!
    echo Right-click and select "Run as administrator"
    echo Press any key to continue . . .
    pause >nul
    exit /b 1
)

:: Set the path to the Visual Studio and WDK environment
:: This assumes Visual Studio 2022 and WDK 10 are installed in default locations
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
if %errorlevel% neq 0 (
    echo [ERROR] Failed to initialize Visual Studio environment.
    echo Make sure Visual Studio 2022 is installed.
    echo Press any key to continue . . .
    pause >nul
    exit /b 1
)

echo Building USBControllerOptimizer.sys with REAL PCI and USB register access...
pushd KernelDriver

:: Create the project file for USBControllerOptimizer
echo Creating USBControllerOptimizer.vcxproj...
(
echo ^<?xml version="1.0" encoding="utf-8"?^>
echo ^<Project DefaultTargets="Build" ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"^>
echo   ^<ItemGroup Label="ProjectConfigurations"^>
echo     ^<ProjectConfiguration Include="Release|x64"^>
echo       ^<Configuration^>Release^</Configuration^>
echo       ^<Platform^>x64^</Platform^>
echo     ^</ProjectConfiguration^>
echo   ^</ItemGroup^>
echo   ^<PropertyGroup Label="Globals"^>
echo     ^<ProjectGuid^>{12345678-1234-1234-1234-123456789012}^</ProjectGuid^>
echo     ^<TargetFrameworkVersion^>v4.5^</TargetFrameworkVersion^>
echo     ^<TemplateGuid^>{dd38f926-8c8e-4d86-9b9b-5c8d4c8c8c8c}^</TemplateGuid^>
echo     ^<ConfigurationType^>Driver^</ConfigurationType^>
echo     ^<DriverType^>KMDF^</DriverType^>
echo     ^<PlatformToolset^>WindowsKernelModeDriver10.0^</PlatformToolset^>
echo   ^</PropertyGroup^>
echo   ^<Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" /^>
echo   ^<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration"^>
echo     ^<TargetVersion^>Windows10^</TargetVersion^>
echo     ^<UseDebugLibraries^>false^</UseDebugLibraries^>
echo     ^<PlatformToolset^>WindowsKernelModeDriver10.0^</PlatformToolset^>
echo     ^<ConfigurationType^>Driver^</ConfigurationType^>
echo     ^<DriverType^>KMDF^</DriverType^>
echo   ^</PropertyGroup^>
echo   ^<Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" /^>
echo   ^<ImportGroup Label="ExtensionSettings"^>
echo   ^</ImportGroup^>
echo   ^<ImportGroup Label="PropertySheets"^>
echo     ^<Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" /^>
echo   ^</ImportGroup^>
echo   ^<PropertyGroup Label="UserMacros" /^>
echo   ^<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'"^>
echo     ^<OutDir^>$(SolutionDir)bin\$(Platform)\$(Configuration)\^</OutDir^>
echo     ^<IntDir^>$(SolutionDir)obj\$(Platform)\$(Configuration)\^</IntDir^>
echo     ^<TargetName^>USBControllerOptimizer^</TargetName^>
echo   ^</PropertyGroup^>
echo   ^<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'"^>
echo     ^<ClCompile^>
echo       ^<TreatWarningAsError^>false^</TreatWarningAsError^>
echo       ^<WarningLevel^>Level4^</WarningLevel^>
echo     ^</ClCompile^>
echo     ^<Link^>
echo       ^<AdditionalDependencies^>ntoskrnl.lib;hal.lib;wdmsec.lib;wmilib.lib;ntstrsafe.lib;wdfldr.lib;wdfdriverentry.lib;%(AdditionalDependencies)^</AdditionalDependencies^>
echo     ^</Link^>
echo   ^</ItemDefinitionGroup^>
echo   ^<ItemGroup^>
echo     ^<ClCompile Include="USBControllerOptimizer.c" /^>
echo   ^</ItemGroup^>
echo   ^<Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" /^>
echo   ^<ImportGroup Label="ExtensionTargets"^>
echo   ^</ImportGroup^>
echo ^</Project^>
) > USBControllerOptimizer.vcxproj

:: Build the driver
msbuild USBControllerOptimizer.vcxproj /p:Configuration="Release" /p:Platform="x64" /t:Rebuild
if %errorlevel% neq 0 (
    echo [ERROR] Failed to build USBControllerOptimizer.sys!
    popd
    pause
    exit /b 1
)
popd

echo [SUCCESS] USBControllerOptimizer.sys built with REAL PCI and USB register access!

echo ========================================
echo REAL USB Controller Optimizer Features:
echo ========================================
echo - REAL PCI configuration space access
echo - REAL USB controller enumeration
echo - REAL MMIO memory mapping
echo - REAL register read/write operations
echo - Support for Intel, AMD, ASMedia, Renesas, VIA
echo - Proper error handling and resource cleanup
echo - Real xHCI/EHCI register definitions
echo - No more stubs or placeholders!
echo ========================================

echo Press any key to exit...
pause >nul
