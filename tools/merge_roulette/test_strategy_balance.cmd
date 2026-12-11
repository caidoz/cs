@echo off
setlocal EnableDelayedExpansion
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if not "!errorlevel!"=="0" goto failed
set "strategyOut=output\strategy-balance"
if not exist "%strategyOut%" mkdir "%strategyOut%"
call :compile tools\merge_roulette\strategy_tests.cpp strategy
if not "!errorlevel!"=="0" goto failed
"%strategyOut%\strategy.exe" > "%strategyOut%\normal.csv" 2> "%strategyOut%\normal.stderr.log"
if not "!errorlevel!"=="0" goto failed
call :compile tools\raid\test_strategy_balance.cpp raid
if not "!errorlevel!"=="0" goto failed
"%strategyOut%\raid.exe" > "%strategyOut%\raid.csv" 2> "%strategyOut%\raid.stderr.log"
if not "!errorlevel!"=="0" goto failed
"%strategyOut%\raid.exe" economy > "%strategyOut%\economy.csv" 2> "%strategyOut%\economy.stderr.log"
if not "!errorlevel!"=="0" goto failed
call :compile tools\merge_roulette\model_tests.cpp model
if not "!errorlevel!"=="0" goto failed
"%strategyOut%\model.exe" > "%strategyOut%\model.log"
if not "!errorlevel!"=="0" goto failed
call :compile tools\raid\test_raid_shop.cpp shop
if not "!errorlevel!"=="0" goto failed
"%strategyOut%\shop.exe" > "%strategyOut%\shop.log"
if not "!errorlevel!"=="0" goto failed
call :compile tools\merge_roulette\balance_sim.cpp growth
if not "!errorlevel!"=="0" goto failed
"%strategyOut%\growth.exe" 0 100 1 > "%strategyOut%\growth.log"
if not "!errorlevel!"=="0" goto failed
for %%S in (defense_merge_progression_tests formation_counterplay_tests damage_share_tests boots_supply_progression_tests build_label_merge_tests strategy_catalog_geometry_tests counter_hint_tests) do (
 call :compile tools\balance\%%S.cpp %%S
 if not "!errorlevel!"=="0" goto failed
 "%strategyOut%\%%S.exe" > "%strategyOut%\%%S.log"
 if not "!errorlevel!"=="0" goto failed
)
echo PASS strategy, boss matchups, supply, recovery, persistence and shop growth
popd
exit /b 0
:compile
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /I Classes "%~1" /Fo:"%strategyOut%\%~2.obj" /Fe:"%strategyOut%\%~2.exe"
exit /b %errorlevel%
:failed
popd
exit /b 1
