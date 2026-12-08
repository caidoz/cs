@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\store-review mkdir output\store-review
cl /nologo /EHsc /std:c++14 /utf-8 tools\store\release_catalog_tests.cpp /Fo:output\store-review\release-catalog.obj /Fe:output\store-review\release-catalog.exe
if errorlevel 1 exit /b 1
output\store-review\release-catalog.exe
exit /b %errorlevel%
