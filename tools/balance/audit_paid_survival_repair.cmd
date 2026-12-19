@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\paid-survival-repair mkdir output\paid-survival-repair
cl /nologo /EHsc /std:c++14 /utf-8 tools\balance\paid_survival_repair_audit.cpp /Fo:output\paid-survival-repair\audit.obj /Fe:output\paid-survival-repair\audit.exe
if errorlevel 1 exit /b 1
output\paid-survival-repair\audit.exe > output\paid-survival-repair\sensitivity.csv
exit /b %errorlevel%
