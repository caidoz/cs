@echo off
setlocal
pushd "%~dp0..\.."
if exist content\swords\approved-b-v10-20261220\runtime\manifest.json (
    call tools\swords\test_approved_runtime.cmd
    exit /b
)
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\sword-grandeur-20261219 mkdir output\sword-grandeur-20261219
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\swords\grandeur_geometry_tests.cpp /Fo:output\sword-grandeur-20261219\geometry.obj /Fe:output\sword-grandeur-20261219\geometry.exe
if errorlevel 1 exit /b 1
output\sword-grandeur-20261219\geometry.exe
if errorlevel 1 exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 tools\swords\test_transform.cpp /Fo:output\sword-grandeur-20261219\transform.obj /Fe:output\sword-grandeur-20261219\transform.exe
if errorlevel 1 exit /b 1
output\sword-grandeur-20261219\transform.exe
if errorlevel 1 exit /b 1
popd
