@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\sword-approved-runtime-20261220 mkdir output\sword-approved-runtime-20261220
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\swords\approved_runtime_geometry_tests.cpp /Fo:output\sword-approved-runtime-20261220\geometry.obj /Fe:output\sword-approved-runtime-20261220\geometry.exe
if errorlevel 1 exit /b 1
output\sword-approved-runtime-20261220\geometry.exe
if not "%errorlevel%"=="0" exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\swords\test_transform.cpp /Fo:output\sword-approved-runtime-20261220\transform.obj /Fe:output\sword-approved-runtime-20261220\transform.exe
if errorlevel 1 exit /b 1
output\sword-approved-runtime-20261220\transform.exe
if not "%errorlevel%"=="0" exit /b 1
popd
