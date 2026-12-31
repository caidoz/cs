@echo off
setlocal
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\armor-two-cells-20261231 mkdir output\armor-two-cells-20261231
for %%T in (compact_equipment model turn_model irregular_footprint supply) do (
 cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\merge_roulette\%%T_tests.cpp /Fo:output\armor-two-cells-20261231\%%T.obj /Fe:output\armor-two-cells-20261231\%%T.exe
 if errorlevel 1 exit /b 1
 output\armor-two-cells-20261231\%%T.exe
 if errorlevel 1 exit /b 1
 if not errorlevel 0 exit /b 1
)
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\balance\boots_supply_progression_tests.cpp /Fo:output\armor-two-cells-20261231\boots.obj /Fe:output\armor-two-cells-20261231\boots.exe
if errorlevel 1 exit /b 1
output\armor-two-cells-20261231\boots.exe
exit /b %errorlevel%
