@echo off
setlocal
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\ranged-growth-20261219 mkdir output\ranged-growth-20261219
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\swords\ranged_geometry_tests.cpp /Fo:output\ranged-growth-20261219\geometry.obj /Fe:output\ranged-growth-20261219\geometry.exe
if errorlevel 1 exit /b 1
output\ranged-growth-20261219\geometry.exe
if errorlevel 1 exit /b 1
popd
