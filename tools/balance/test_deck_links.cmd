@echo off
setlocal
pushd "%~dp0..\.."
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if not "%ERRORLEVEL%"=="0" exit /b 1
cl /nologo /EHsc /O2 /std:c++14 /utf-8 /I Classes tools\balance\deck_link_balance_tests.cpp /Fo:output\deck-links-rebalance-20261226\balance.obj /Fe:output\deck-links-rebalance-20261226\balance.exe
if not "%ERRORLEVEL%"=="0" exit /b 1
output\deck-links-rebalance-20261226\balance.exe > output\deck-links-rebalance-20261226\balance-audit.csv
if not "%ERRORLEVEL%"=="0" exit /b 1
popd
