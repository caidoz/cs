@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\battle-status mkdir output\battle-status
cl /nologo /EHsc /std:c++14 /utf-8 tools\crew\test_status_identity.cpp /Fo:output\battle-status\identity.obj /Fe:output\battle-status\identity.exe
if errorlevel 1 exit /b 1
output\battle-status\identity.exe %*
