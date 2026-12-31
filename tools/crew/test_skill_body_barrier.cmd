@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\single-target-body-stop-20261228 mkdir output\single-target-body-stop-20261228
cl /nologo /EHsc /std:c++14 /utf-8 tools\crew\test_skill_body_barrier.cpp /Fo:output\single-target-body-stop-20261228\barrier.obj /Fe:output\single-target-body-stop-20261228\barrier.exe
if errorlevel 1 exit /b 1
output\single-target-body-stop-20261228\barrier.exe
