@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\qa10h-20261208 mkdir output\qa10h-20261208
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\starter_pacing_audit.cpp /Fo:output\qa10h-20261208\starter-pacing.obj /Fe:output\qa10h-20261208\starter-pacing.exe
if errorlevel 1 exit /b 1
output\qa10h-20261208\starter-pacing.exe > output\qa10h-20261208\starter-material-%1.csv
if errorlevel 1 exit /b 1
output\qa10h-20261208\starter-pacing.exe simulate > output\qa10h-20261208\starter-time-%1.json
exit /b %errorlevel%
