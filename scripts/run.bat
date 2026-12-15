@echo off
setlocal

set "CMAKE_EXE=C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"

cd /d "%~dp0.."
if not exist "build" mkdir "build"
cd "build"

"%CMAKE_EXE%" -G "Visual Studio 18 2026" ..
if errorlevel 1 exit /b 1

"%CMAKE_EXE%" --build . --config Debug
if errorlevel 1 exit /b 1

for %%f in (*.slnx *.sln) do (
  start "" "%%f"
  exit /b 0
)
