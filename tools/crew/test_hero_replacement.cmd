@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\hero-skill-replacement-20261228 mkdir output\hero-skill-replacement-20261228
cl /nologo /EHsc /std:c++14 /utf-8 tools\crew\test_hero_replacement.cpp /Fo:output\hero-skill-replacement-20261228\replacement.obj /Fe:output\hero-skill-replacement-20261228\replacement.exe
if errorlevel 1 exit /b 1
output\hero-skill-replacement-20261228\replacement.exe
