@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\feature-release-20261221 mkdir output\feature-release-20261221
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\features\feature_availability_tests.cpp /Fo:output\feature-release-20261221\policy.obj /Fe:output\feature-release-20261221\policy.exe
if errorlevel 1 exit /b 1
output\feature-release-20261221\policy.exe
exit /b %errorlevel%
