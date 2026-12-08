@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\raid mkdir output\raid
cl /nologo /EHsc /std:c++14 /utf-8 tools\raid\test_boss_entrance.cpp /Fo:output\raid\boss-entrance.obj /Fe:output\raid\boss-entrance.exe
if errorlevel 1 exit /b 1
output\raid\boss-entrance.exe
