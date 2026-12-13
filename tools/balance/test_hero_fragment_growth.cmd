@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\hero-fragment-growth mkdir output\hero-fragment-growth
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\hero_fragment_growth_tests.cpp /Fo:output\hero-fragment-growth\model.obj /Fe:output\hero-fragment-growth\model.exe
if errorlevel 1 exit /b 1
output\hero-fragment-growth\model.exe
