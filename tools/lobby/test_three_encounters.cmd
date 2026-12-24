@echo off
setlocal
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\three-tutorial-20261223 mkdir output\three-tutorial-20261223
cl /nologo /EHsc /std:c++14 /utf-8 tools\lobby\three_encounter_tests.cpp /Fo:output\three-tutorial-20261223\model.obj /Fe:output\three-tutorial-20261223\model.exe
if errorlevel 1 exit /b 1
output\three-tutorial-20261223\model.exe
if errorlevel 1 exit /b 1
popd
