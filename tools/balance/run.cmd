@echo off
setlocal EnableDelayedExpansion
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if not "!errorlevel!"=="0" exit /b 1
if not exist output\balance mkdir output\balance
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\balance\audit.cpp /Fo:output\balance\audit.obj /Fe:output\balance\audit.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\audit.exe > output\balance\audit.csv
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\balance_sim.cpp /Fo:output\balance\combat.obj /Fe:output\balance\combat.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\combat.exe > output\balance\combat.txt
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\tests.cpp /Fo:output\balance\tests.obj /Fe:output\balance\tests.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\tests.exe
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\cannon_tactics_tests.cpp /Fo:output\balance\cannon-tactics.obj /Fe:output\balance\cannon-tactics.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\cannon-tactics.exe
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\siege_opponent_tests.cpp /Fo:output\balance\siege-opponent.obj /Fe:output\balance\siege-opponent.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\siege-opponent.exe
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\siege_turn_presentation_tests.cpp /Fo:output\balance\siege-turn.obj /Fe:output\balance\siege-turn.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\siege-turn.exe
if not "!errorlevel!"=="0" exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\hero_party_grid_tests.cpp /Fo:output\balance\hero-party-grid.obj /Fe:output\balance\hero-party-grid.exe
if not "!errorlevel!"=="0" exit /b 1
output\balance\hero-party-grid.exe
if not "!errorlevel!"=="0" exit /b 1
for %%S in (tools\raid\test_boss_raid.cpp tools\items\test_material_economy.cpp tools\castles\room_growth_tests.cpp tools\castles\test_castle_growth.cpp tools\castles\test_construction_loot.cpp tools\castles\turret_progression_tests.cpp tools\crew\test_ally_balance.cpp tools\balance\defense_merge_progression_tests.cpp tools\balance\formation_counterplay_tests.cpp tools\balance\damage_share_tests.cpp tools\balance\boots_supply_progression_tests.cpp tools\balance\build_label_merge_tests.cpp) do (
 cl /nologo /EHsc /std:c++14 /utf-8 %%S /Fo:output\balance\%%~nS.obj /Fe:output\balance\%%~nS.exe
 if not "!errorlevel!"=="0" exit /b 1
 output\balance\%%~nS.exe
 if not "!errorlevel!"=="0" exit /b 1
)
exit /b 0
