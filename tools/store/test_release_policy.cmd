@echo off
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\store-review mkdir output\store-review
cl /nologo /EHsc /std:c++14 /utf-8 tools\store\release_policy_test.cpp /Fo:output\store-review\policy-debug.obj /Fe:output\store-review\policy-debug.exe
if errorlevel 1 exit /b 1
output\store-review\policy-debug.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 /DNDEBUG tools\store\release_policy_test.cpp /Fo:output\store-review\policy-release.obj /Fe:output\store-review\policy-release.exe
if errorlevel 1 exit /b 1
output\store-review\policy-release.exe
