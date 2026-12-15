@echo off
setlocal
cd /d "%~dp0"
if not defined CXX set "CXX=g++"
if not defined FREEGLUT_ROOT if exist "vendor\freeglut\lib\libfreeglut_static.a" set "FREEGLUT_ROOT=%CD%\vendor\freeglut"
if not exist bin mkdir bin
if /I "%~1"=="test" goto tests
if not defined FREEGLUT_ROOT (
  echo Set FREEGLUT_ROOT to the FreeGLUT folder containing include and lib.
  exit /b 1
)
"%CXX%" -std=c++17 -O2 -Wall -Wextra -DFREEGLUT_STATIC main.cpp graphics\*.cpp game\*.cpp -I"%FREEGLUT_ROOT%\include" -L"%FREEGLUT_ROOT%\lib" -lfreeglut_static -lopengl32 -lwinmm -lgdi32 -o bin\SpaceOdyssey3D.exe
if errorlevel 1 exit /b 1
:tests
"%CXX%" -std=c++17 -O2 -Wall -Wextra tests\test_algorithms.cpp graphics\*.cpp game\*.cpp -o bin\test_algorithms.exe
if errorlevel 1 exit /b 1
bin\test_algorithms.exe
exit /b %errorlevel%
