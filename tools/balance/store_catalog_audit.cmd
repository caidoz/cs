@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\store-catalog-audit mkdir output\store-catalog-audit
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\store_catalog_audit.cpp /Fo:output\store-catalog-audit\audit.obj /Fe:output\store-catalog-audit\audit.exe
if errorlevel 1 exit /b 1
output\store-catalog-audit\audit.exe > output\store-catalog-audit\compiled.json
