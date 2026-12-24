@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\tutorial-five-20261222 mkdir output\tutorial-five-20261222
cl /nologo /EHsc /std:c++14 /utf-8 tools\lobby\five_tutorial_tests.cpp /Fo:output\tutorial-five-20261222\model.obj /Fe:output\tutorial-five-20261222\model.exe
if errorlevel 1 exit /b 1
output\tutorial-five-20261222\model.exe
if errorlevel 1 exit /b 1
if not errorlevel 0 exit /b 1
popd
