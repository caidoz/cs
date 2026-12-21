@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\title-brand-20261221 mkdir output\title-brand-20261221
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\ui\title_cruise_tests.cpp /Fo:output\title-brand-20261221\cruise.obj /Fe:output\title-brand-20261221\cruise.exe
if errorlevel 1 exit /b 1
output\title-brand-20261221\cruise.exe
