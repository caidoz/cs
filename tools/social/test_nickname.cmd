@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\nickname mkdir output\nickname
cl /nologo /EHsc /std:c++14 /utf-8 tools\social\nickname_tests.cpp /Fo:output\nickname\policy.obj /Fe:output\nickname\policy.exe
if errorlevel 1 exit /b 1
output\nickname\policy.exe
