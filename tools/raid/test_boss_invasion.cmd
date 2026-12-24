@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\boss-invasion-20261222 mkdir output\boss-invasion-20261222
cl /nologo /EHsc /std:c++14 /utf-8 tools\raid\test_boss_invasion.cpp /Fo:output\boss-invasion-20261222\model.obj /Fe:output\boss-invasion-20261222\model.exe
if errorlevel 1 exit /b 1
output\boss-invasion-20261222\model.exe
if errorlevel 1 exit /b 1
popd
