@echo off
setlocal
cd /d "%~dp0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo Visual Studio Installer is missing.
  exit /b 1
)
pushd "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
for /f "tokens=*" %%i in ('vswhere.exe -latest -version "[17.0,18.0)" -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set "VSINSTALL=%%i"
popd
if not defined VSINSTALL (
  echo Install Visual Studio 2022 with Desktop development with C++.
  exit /b 1
)
set "CMAKE=%VSINSTALL%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
set "CTEST=%VSINSTALL%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\ctest.exe"
if /I "%~1"=="open" if exist "build\visual-studio\SpaceOdyssey3D.sln" goto open
"%CMAKE%" --preset vs2022-x64
if errorlevel 1 exit /b 1
"%CMAKE%" --build --preset vs-debug --parallel 2
if errorlevel 1 exit /b 1
"%CTEST%" --preset vs-debug
if errorlevel 1 exit /b 1
if /I "%~1"=="run" start "" /D "%CD%" "build\visual-studio\Debug\SpaceOdyssey3D.exe"
if /I "%~1"=="open" goto open
exit /b 0
:open
start "" "%VSINSTALL%\Common7\IDE\devenv.exe" "%CD%\build\visual-studio\SpaceOdyssey3D.sln"
exit /b 0
