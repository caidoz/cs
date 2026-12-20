@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\items\diana_flat_geometry_tests.cpp /Fo:output\diana-flat-v1-20261220\geometry.obj /Fe:output\diana-flat-v1-20261220\geometry.exe
if errorlevel 1 exit /b 1
output\diana-flat-v1-20261220\geometry.exe
if not "%errorlevel%"=="0" exit /b 1
popd
