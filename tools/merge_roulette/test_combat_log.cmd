@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\combat-log mkdir output\combat-log
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\combat_log_tests.cpp /Fo:output\combat-log\tests.obj /Fe:output\combat-log\tests.exe
if errorlevel 1 exit /b 1
output\combat-log\tests.exe
