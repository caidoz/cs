@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\growth-journey mkdir output\growth-journey
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\growth_journey_tests.cpp /Fo:output\growth-journey\model.obj /Fe:output\growth-journey\model.exe
if errorlevel 1 exit /b 1
output\growth-journey\model.exe
