@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /W4 tools\lobby\qa_symbol_probe.cpp /Fo:output\qa-followup-20261207\symbol-probe.obj /Fe:output\qa-followup-20261207\symbol-probe.exe
