@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\button-color-policy-20261228 mkdir output\button-color-policy-20261228
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\ui\button_color_policy_tests.cpp /Fo:output\button-color-policy-20261228\colors.obj /Fe:output\button-color-policy-20261228\colors.exe
if errorlevel 1 exit /b 1
output\button-color-policy-20261228\colors.exe
