@echo off
setlocal
set "PATH=%PATH%;C:\Program Files (x86)\Microsoft Visual Studio\Installer"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 /W4 /I Classes tools\ios\test_native_types.cpp /Fo:output\ios-cleanup-20261221\native-types.obj /Fe:output\ios-cleanup-20261221\native-types.exe
if errorlevel 1 exit /b 1
output\ios-cleanup-20261221\native-types.exe
if errorlevel 1 exit /b 1
echo PASS native bridge signatures, fixed-width transport, UTF-8 byte boundaries and signed capacities
