@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\tutorial-elder-strongest-20261228 mkdir output\tutorial-elder-strongest-20261228
cl /nologo /EHsc /std:c++14 /utf-8 tools\crew\test_strongest_placement.cpp /Fo:output\tutorial-elder-strongest-20261228\placement.obj /Fe:output\tutorial-elder-strongest-20261228\placement.exe
if errorlevel 1 exit /b 1
output\tutorial-elder-strongest-20261228\placement.exe
