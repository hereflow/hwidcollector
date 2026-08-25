@echo off
setlocal

set CONFIG=Release
set PLATFORM=x64

where msbuild >nul 2>nul
if %errorlevel% equ 0 (
    set "MSBUILD=msbuild"
) else (
    for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
)

if not defined MSBUILD (
    echo [!] MSBuild not found. Install Visual Studio with the C++ workload
    echo     or run this from a Developer Command Prompt.
    pause
    exit /b 1
)

echo [*] Building hwidcollector (%CONFIG% ^| %PLATFORM%)...
"%MSBUILD%" hwidcollector.sln /p:Configuration=%CONFIG% /p:Platform=%PLATFORM% /m /nologo /v:minimal

if %errorlevel% neq 0 (
    echo [FAIL] Build failed.
    pause
    exit /b 1
)

echo [OK] Build succeeded: build\%CONFIG%\hwidcollector.exe
echo [*] Running...
"build\%CONFIG%\hwidcollector.exe"
