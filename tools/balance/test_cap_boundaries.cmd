@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\cap-audit mkdir output\cap-audit
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\cap_boundary_tests.cpp /Fo:output\cap-audit\boundaries.obj /Fe:output\cap-audit\boundaries.exe
if errorlevel 1 exit /b 1
output\cap-audit\boundaries.exe
