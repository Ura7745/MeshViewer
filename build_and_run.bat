@echo off
rem Build and run (Windows). Change VCPKG_ROOT if vcpkg is installed elsewhere.
set VCPKG_ROOT=C:\vcpkg
cd /d "%~dp0"
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake
if errorlevel 1 goto fail
cmake --build build --config Debug
if errorlevel 1 goto fail
build\Debug\MeshViewer.exe
pause
exit /b 0
:fail
echo BUILD FAILED
pause
exit /b 1
