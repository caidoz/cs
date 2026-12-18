@echo off
setlocal
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\merge-roulette mkdir output\merge-roulette
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /I Classes tools\merge_roulette\crew_chest_unlock_tests.cpp /Fo:output\merge-roulette\crew-chest-unlocks.obj /Fe:output\merge-roulette\crew-chest-unlocks.exe
if errorlevel 1 exit /b 1
output\merge-roulette\crew-chest-unlocks.exe
if errorlevel 1 exit /b 1
popd
