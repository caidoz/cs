@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\merge_roulette\formation_spacing_tests.cpp /Fo:output\formation-spacing-tests.obj /Fe:output\formation-spacing-tests.exe
if errorlevel 1 exit /b 1
output\formation-spacing-tests.exe
