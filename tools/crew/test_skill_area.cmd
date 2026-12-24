@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
cl /nologo /EHsc /std:c++14 /utf-8 tools\crew\test_skill_area.cpp /Fo:output\skill-complete-20261224\area\test.obj /Fe:output\skill-complete-20261224\area\test.exe
if errorlevel 1 exit /b 1
output\skill-complete-20261224\area\test.exe
