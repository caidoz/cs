@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\haptics-review-20261221 mkdir output\haptics-review-20261221
cl /nologo /EHsc /std:c++14 tools\settings\haptics_policy_tests.cpp /Fo:output\haptics-review-20261221\policy.obj /Fe:output\haptics-review-20261221\policy.exe
if errorlevel 1 exit /b 1
output\haptics-review-20261221\policy.exe
