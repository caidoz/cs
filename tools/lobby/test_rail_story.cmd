@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\gameplay-guides mkdir output\gameplay-guides
cl /nologo /EHsc /std:c++14 /utf-8 tools\lobby\test_rail_story.cpp /Fo:output\gameplay-guides\model.obj /Fe:output\gameplay-guides\model.exe
if errorlevel 1 exit /b 1
output\gameplay-guides\model.exe
