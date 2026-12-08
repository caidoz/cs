@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\balance mkdir output\balance
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\balance\early_progression_tests.cpp /Fo:output\balance\early-progression.obj /Fe:output\balance\early-progression.exe
if errorlevel 1 exit /b 1
output\balance\early-progression.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\balance\hero_region_fragment_tests.cpp /Fo:output\balance\hero-region-fragments.obj /Fe:output\balance\hero-region-fragments.exe
if errorlevel 1 exit /b 1
output\balance\hero-region-fragments.exe
