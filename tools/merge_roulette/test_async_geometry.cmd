@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\async-siege mkdir output\async-siege
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\async_geometry_tests.cpp /Fo:output\async-siege\geometry.obj /Fe:output\async-siege\geometry.exe
if errorlevel 1 exit /b 1
output\async-siege\geometry.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\siege_turn_presentation_tests.cpp /Fo:output\async-siege\presentation.obj /Fe:output\async-siege\presentation.exe
if errorlevel 1 exit /b 1
output\async-siege\presentation.exe
