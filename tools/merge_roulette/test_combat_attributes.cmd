@echo off
setlocal
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\merge-roulette mkdir output\merge-roulette
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /I Classes tools\merge_roulette\combat_attributes_tests.cpp /Fo:output\merge-roulette\combat-attributes.obj /Fe:output\merge-roulette\combat-attributes.exe
if errorlevel 1 exit /b 1
output\merge-roulette\combat-attributes.exe
if errorlevel 1 exit /b 1
popd
