@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\shared-buttons mkdir output\shared-buttons
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /W4 tools\ui\scroll_kinetics_tests.cpp /Fo:output\shared-buttons\scroll.obj /Fe:output\shared-buttons\scroll.exe
if errorlevel 1 exit /b 1
output\shared-buttons\scroll.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /W4 tools\ui\button_layout_tests.cpp /Fo:output\shared-buttons\layout.obj /Fe:output\shared-buttons\layout.exe
if errorlevel 1 exit /b 1
output\shared-buttons\layout.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /W4 tools\castles\retro_ui_layout_tests.cpp /Fo:output\shared-buttons\popup-layout.obj /Fe:output\shared-buttons\popup-layout.exe
if errorlevel 1 exit /b 1
output\shared-buttons\popup-layout.exe
if errorlevel 1 exit /b 1
python tools\ui\check_button_contract.py
