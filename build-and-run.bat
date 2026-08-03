@echo off
setlocal

set "ROOT=%~dp0"
set "SOLUTION=%ROOT%ChatGPRayTrace.sln"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "MSBUILD="

if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
)

if not defined MSBUILD (
    echo Nem talalom az MSBuild.exe programot.
    echo.
    echo Telepitsd a Visual Studio 2022 Community kiadast a "Desktop development with C++" workload-del,
    echo vagy nyisd meg kezzel ezt a fajlt: %SOLUTION%
    pause
    exit /b 1
)

echo Projekt forditasa Release x64 modban...
"%MSBUILD%" "%SOLUTION%" /m /p:Configuration=Release /p:Platform=x64
if errorlevel 1 (
    echo.
    echo A forditas sikertelen volt. Nyisd meg a megjeleno hibakat Visual Studioban.
    pause
    exit /b 1
)

set "APP=%ROOT%x64\Release\ChatGPRayTrace.exe"
if not exist "%APP%" (
    echo A kesz program nem talalhato itt: %APP%
    pause
    exit /b 1
)

echo Inditas: %APP%
start "" "%APP%"
