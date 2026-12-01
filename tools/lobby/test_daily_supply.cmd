@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\daily-supply mkdir output\daily-supply
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /W4 tools\lobby\test_daily_supply.cpp /Fo:output\daily-supply\test.obj /Fe:output\daily-supply\test.exe
if errorlevel 1 exit /b 1
output\daily-supply\test.exe
