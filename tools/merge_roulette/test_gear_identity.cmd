@echo off
setlocal
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\gear-identity-20261231 mkdir output\gear-identity-20261231
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\merge_roulette\gear_identity_tests.cpp /Fo:output\gear-identity-20261231\test.obj /Fe:output\gear-identity-20261231\test.exe
if errorlevel 1 exit /b 1
output\gear-identity-20261231\test.exe
exit /b %errorlevel%
