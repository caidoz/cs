@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\castles\test_named_room_presentation.cpp /Fo:output\castle-named-rooms-20261224\names.obj /Fe:output\castle-named-rooms-20261224\names.exe
if errorlevel 1 exit /b 1
output\castle-named-rooms-20261224\names.exe output\castle-named-rooms-20261224\all-rooms.tsv
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /utf-8 tools\castles\test_castle_growth.cpp /Fo:output\castle-named-rooms-20261224\growth.obj /Fe:output\castle-named-rooms-20261224\growth.exe
if errorlevel 1 exit /b 1
output\castle-named-rooms-20261224\growth.exe
if errorlevel 1 exit /b 1
echo PASS existing 19-castle paid upgrade and inheritance model
