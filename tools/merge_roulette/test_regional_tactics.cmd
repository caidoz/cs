@echo off
setlocal
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\merge-roulette mkdir output\merge-roulette
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /I Classes tools\merge_roulette\regional_tactics_tests.cpp /Fo:output\merge-roulette\regional-tactics.obj /Fe:output\merge-roulette\regional-tactics.exe > output\regional-tactics-compile.log
if errorlevel 1 exit /b 1
output\merge-roulette\regional-tactics.exe > output\regional-tactics-model.csv 2> output\regional-tactics-model.stderr.log
if errorlevel 1 exit /b 1
type output\regional-tactics-model.stderr.log
popd
