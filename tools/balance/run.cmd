@echo off
setlocal EnableDelayedExpansion
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if not "!errorlevel!"=="0" exit /b 1
if not exist output\balance mkdir output\balance
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\balance\audit.cpp /Fo:output\balance\audit.obj /Fe:output\balance\audit.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\audit.exe > output\balance\audit.csv
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\balance_sim.cpp /Fo:output\balance\combat.obj /Fe:output\balance\combat.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\combat.exe > output\balance\combat.txt
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\tests.cpp /Fo:output\balance\tests.obj /Fe:output\balance\tests.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\tests.exe
if not "!errorlevel!"=="0" exit /b 1
for %%S in (tools\raid\test_boss_raid.cpp tools\items\test_material_economy.cpp tools\castles\room_growth_tests.cpp tools\castles\test_castle_growth.cpp tools\castles\test_construction_loot.cpp tools\crew\test_ally_balance.cpp) do (
 cl /nologo /EHsc /std:c++14 /utf-8 %%S /Fo:output\balance\%%~nS.obj /Fe:output\balance\%%~nS.exe
 if not "!errorlevel!"=="0" exit /b 1
 output\balance\%%~nS.exe
 if not "!errorlevel!"=="0" exit /b 1
)
