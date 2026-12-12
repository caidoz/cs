@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\funnel mkdir output\funnel
cl /nologo /EHsc /std:c++14 /utf-8 tools\analytics\funnel_client_tests.cpp /Fo:output\funnel\client.obj /Fe:output\funnel\client.exe
if errorlevel 1 exit /b 1
output\funnel\client.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 /DFUNNEL_TEST_RELEASE tools\analytics\funnel_client_tests.cpp /Fo:output\funnel\client-release.obj /Fe:output\funnel\client-release.exe
if errorlevel 1 exit /b 1
output\funnel\client-release.exe
