@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\siege-duel mkdir output\siege-duel
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\merge_roulette\siege_opponent_tests.cpp /Fo:output\siege-duel\opponent.obj /Fe:output\siege-duel\opponent.exe
if errorlevel 1 exit /b 1
output\siege-duel\opponent.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\merge_roulette\siege_duel_tests.cpp /Fo:output\siege-duel\duel.obj /Fe:output\siege-duel\duel.exe
if errorlevel 1 exit /b 1
output\siege-duel\duel.exe %* > output\siege-duel\calibration.csv
