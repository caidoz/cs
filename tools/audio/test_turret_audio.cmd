@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output mkdir output
cl /nologo /EHsc /std:c++14 /utf-8 tools\audio\test_turret_audio.cpp /Fo:output\turret-audio-tests.obj /Fe:output\turret-audio-tests.exe
if errorlevel 1 exit /b 1
output\turret-audio-tests.exe
