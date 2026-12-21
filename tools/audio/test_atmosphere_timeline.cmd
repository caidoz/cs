@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\swamp-atmosphere-20261221 mkdir output\swamp-atmosphere-20261221
cl /nologo /EHsc /std:c++14 tools\audio\atmosphere_timeline_tests.cpp /Fo:output\swamp-atmosphere-20261221\timeline.obj /Fe:output\swamp-atmosphere-20261221\timeline.exe
if errorlevel 1 exit /b 1
output\swamp-atmosphere-20261221\timeline.exe
