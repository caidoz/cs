@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\raid mkdir output\raid
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /W4 tools\raid\test_complex_monsters.cpp /Fo:output\raid\complex-monsters.obj /Fe:output\raid\complex-monsters.exe
if errorlevel 1 exit /b 1
output\raid\complex-monsters.exe
