@echo off
setlocal
for %%I in ("%~dp0..") do set "REPO_ROOT=%%~fI"
if not defined QT_ROOT set "QT_ROOT=C:\Qt\Qt5.12.0\5.12.0\msvc2017_64"
if not defined VCVARS64 set "VCVARS64=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
call "%VCVARS64%"
set "PATH=%QT_ROOT%\bin;%PATH%"
cmake --build "%REPO_ROOT%\build-release-win"
endlocal
