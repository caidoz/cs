@echo off
setlocal
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\irregular-restore mkdir output\irregular-restore
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\merge_roulette\irregular_footprint_tests.cpp /Fo:output\irregular-restore\model.obj /Fe:output\irregular-restore\model.exe
if errorlevel 1 exit /b 1
output\irregular-restore\model.exe
if not "%errorlevel%"=="0" exit /b 1
popd
