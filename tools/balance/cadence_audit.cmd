@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\balance mkdir output\balance
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\balance\cadence_audit.cpp /Fo:output\balance\cadence-audit.obj /Fe:output\balance\cadence-audit.exe
if errorlevel 1 exit /b 1
output\balance\cadence-audit.exe > output\balance\cadence-live-economy.json
if errorlevel 1 exit /b 1
echo PASS compiled economy exported without account writes
