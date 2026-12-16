@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\f2p-clock-20261215 mkdir output\f2p-clock-20261215
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\balance\f2p_clock_export.cpp /Fo:output\f2p-clock-20261215\export.obj /Fe:output\f2p-clock-20261215\export.exe
if errorlevel 1 exit /b 1
output\f2p-clock-20261215\export.exe > output\f2p-clock-20261215\runtime.json
if errorlevel 1 exit /b 1
python tools\balance\simulate_f2p_clock.py
exit /b %errorlevel%
