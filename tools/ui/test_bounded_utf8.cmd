@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\ui mkdir output\ui
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\ui\test_bounded_utf8.cpp /Fo:output\ui\bounded-utf8.obj /Fe:output\ui\bounded-utf8.exe
if errorlevel 1 exit /b 1
output\ui\bounded-utf8.exe
exit /b %errorlevel%
