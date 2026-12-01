@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\progression mkdir output\progression
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\lobby\progression_tests.cpp /Fo:output\progression\tests.obj /Fe:output\progression\tests.exe
if errorlevel 1 exit /b 1
output\progression\tests.exe
