@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\battle-supply-20261220 mkdir output\battle-supply-20261220
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\merge_roulette\supply_tests.cpp /Fo:output\battle-supply-20261220\model.obj /Fe:output\battle-supply-20261220\model.exe
if errorlevel 1 exit /b 1
output\battle-supply-20261220\model.exe
exit /b %errorlevel%
