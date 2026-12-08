@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
python tools\lobby\prepare_public_profile_probe.py
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 /I Classes tools\lobby\qa_public_profile_probe.cpp /Fo:output\qa-autonomous-5h-20261207\public-profile-probe.obj /Fe:output\qa-autonomous-5h-20261207\public-profile-probe.exe
if errorlevel 1 exit /b 1
output\qa-autonomous-5h-20261207\public-profile-probe.exe
