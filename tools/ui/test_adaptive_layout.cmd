@echo off
setlocal
pushd "%~dp0..\.."
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\adaptive-ui-tests mkdir output\adaptive-ui-tests
cl /nologo /EHsc /std:c++14 /utf-8 /I Classes tools\ui\adaptive_layout_tests.cpp /Fo:output\adaptive-ui-tests\tests.obj /Fe:output\adaptive-ui-tests\tests.exe
if errorlevel 1 exit /b 1
output\adaptive-ui-tests\tests.exe
if errorlevel 1 exit /b 1
popd
