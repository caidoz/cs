@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\castle-effects-audit mkdir output\castle-effects-audit
cl /nologo /EHsc /std:c++14 /utf-8 tools\castles\test_motion.cpp /Fo:output\castle-effects-audit\motion.obj /Fe:output\castle-effects-audit\motion.exe
if errorlevel 1 exit /b 1
output\castle-effects-audit\motion.exe
