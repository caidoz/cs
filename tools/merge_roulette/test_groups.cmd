@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\merge-roulette mkdir output\merge-roulette
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\group_encounter_tests.cpp /Fo:output\merge-roulette\groups.obj /Fe:output\merge-roulette\groups.exe
if errorlevel 1 exit /b 1
output\merge-roulette\groups.exe
