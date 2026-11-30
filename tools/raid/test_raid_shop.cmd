@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\raid mkdir output\raid
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /W4 tools\raid\test_raid_shop.cpp /Fo:output\raid\raid-shop.obj /Fe:output\raid\raid-shop.exe
if errorlevel 1 exit /b 1
output\raid\raid-shop.exe %*
