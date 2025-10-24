@echo off
setlocal

echo ========================================
echo AUTOTWEAK Ultimate Real - Build USB Controller Optimizer (Final)
echo ========================================

echo Building USBControllerOptimizer.sys with SAFE PCI and USB register access...
pushd KernelDriver

:: Create simple project file
echo Creating simple project file...
echo ^<?xml version="1.0" encoding="utf-8"?^> > USBControllerOptimizer.vcxproj
echo ^<Project DefaultTargets="Build" ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"^> >> USBControllerOptimizer.vcxproj
echo   ^<ItemGroup Label="ProjectConfigurations"^> >> USBControllerOptimizer.vcxproj
echo     ^<ProjectConfiguration Include="Release|x64"^> >> USBControllerOptimizer.vcxproj
echo       ^<Configuration^>Release^</Configuration^> >> USBControllerOptimizer.vcxproj
echo       ^<Platform^>x64^</Platform^> >> USBControllerOptimizer.vcxproj
echo     ^</ProjectConfiguration^> >> USBControllerOptimizer.vcxproj
echo   ^</ItemGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<PropertyGroup Label="Globals"^> >> USBControllerOptimizer.vcxproj
echo     ^<ProjectGuid^>{12345678-1234-1234-1234-123456789012}^</ProjectGuid^> >> USBControllerOptimizer.vcxproj
echo     ^<TargetFrameworkVersion^>v4.5^</TargetFrameworkVersion^> >> USBControllerOptimizer.vcxproj
echo     ^<TemplateGuid^>{dd38f926-8c8e-4d86-9b9b-5c8d4c8c8c8c}^</TemplateGuid^> >> USBControllerOptimizer.vcxproj
echo     ^<ConfigurationType^>Driver^</ConfigurationType^> >> USBControllerOptimizer.vcxproj
echo     ^<DriverType^>KMDF^</DriverType^> >> USBControllerOptimizer.vcxproj
echo     ^<PlatformToolset^>WindowsKernelModeDriver10.0^</PlatformToolset^> >> USBControllerOptimizer.vcxproj
echo   ^</PropertyGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" /^> >> USBControllerOptimizer.vcxproj
echo   ^<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration"^> >> USBControllerOptimizer.vcxproj
echo     ^<TargetVersion^>Windows10^</TargetVersion^> >> USBControllerOptimizer.vcxproj
echo     ^<UseDebugLibraries^>false^</UseDebugLibraries^> >> USBControllerOptimizer.vcxproj
echo     ^<PlatformToolset^>WindowsKernelModeDriver10.0^</PlatformToolset^> >> USBControllerOptimizer.vcxproj
echo     ^<ConfigurationType^>Driver^</ConfigurationType^> >> USBControllerOptimizer.vcxproj
echo     ^<DriverType^>KMDF^</DriverType^> >> USBControllerOptimizer.vcxproj
echo   ^</PropertyGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" /^> >> USBControllerOptimizer.vcxproj
echo   ^<ImportGroup Label="ExtensionSettings"^> >> USBControllerOptimizer.vcxproj
echo   ^</ImportGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<ImportGroup Label="PropertySheets"^> >> USBControllerOptimizer.vcxproj
echo     ^<Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" /^> >> USBControllerOptimizer.vcxproj
echo   ^</ImportGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<PropertyGroup Label="UserMacros" /^> >> USBControllerOptimizer.vcxproj
echo   ^<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'"^> >> USBControllerOptimizer.vcxproj
echo     ^<OutDir^>bin\x64\Release\^</OutDir^> >> USBControllerOptimizer.vcxproj
echo     ^<IntDir^>obj\x64\Release\^</IntDir^> >> USBControllerOptimizer.vcxproj
echo     ^<TargetName^>USBControllerOptimizer^</TargetName^> >> USBControllerOptimizer.vcxproj
echo   ^</PropertyGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'"^> >> USBControllerOptimizer.vcxproj
echo     ^<ClCompile^> >> USBControllerOptimizer.vcxproj
echo       ^<TreatWarningAsError^>false^</TreatWarningAsError^> >> USBControllerOptimizer.vcxproj
echo       ^<WarningLevel^>Level4^</WarningLevel^> >> USBControllerOptimizer.vcxproj
echo     ^</ClCompile^> >> USBControllerOptimizer.vcxproj
echo     ^<Link^> >> USBControllerOptimizer.vcxproj
echo       ^<AdditionalDependencies^>ntoskrnl.lib;hal.lib;wdmsec.lib;wmilib.lib;ntstrsafe.lib;wdfldr.lib;wdfdriverentry.lib;%(AdditionalDependencies)^</AdditionalDependencies^> >> USBControllerOptimizer.vcxproj
echo     ^</Link^> >> USBControllerOptimizer.vcxproj
echo   ^</ItemDefinitionGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<ItemGroup^> >> USBControllerOptimizer.vcxproj
echo     ^<ClCompile Include="USBControllerOptimizer.c" /^> >> USBControllerOptimizer.vcxproj
echo   ^</ItemGroup^> >> USBControllerOptimizer.vcxproj
echo   ^<Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" /^> >> USBControllerOptimizer.vcxproj
echo   ^<ImportGroup Label="ExtensionTargets"^> >> USBControllerOptimizer.vcxproj
echo   ^</ImportGroup^> >> USBControllerOptimizer.vcxproj
echo ^</Project^> >> USBControllerOptimizer.vcxproj

:: Build the driver
msbuild USBControllerOptimizer.vcxproj /p:Configuration="Release" /p:Platform="x64" /t:Rebuild
if %errorlevel% neq 0 (
    echo [ERROR] Failed to build USBControllerOptimizer.sys!
    popd
    pause
    exit /b 1
)
popd

echo [SUCCESS] USBControllerOptimizer.sys built with SAFE PCI and USB register access!

echo ========================================
echo SAFE USB Controller Optimizer Features:
echo ========================================
echo - SAFE PCI configuration space access
echo - SAFE USB controller enumeration
echo - SAFE MMIO memory mapping
echo - SAFE register read/write operations
echo - Support for Intel, AMD, ASMedia, Renesas, VIA
echo - Proper error handling and resource cleanup
echo - Real xHCI/EHCI register definitions
echo - NO DANGEROUS OPERATIONS!
echo - NO CONTROLLER RESETS!
echo - SAFE AND STABLE!
echo ========================================

echo Press any key to exit...
pause >nul
