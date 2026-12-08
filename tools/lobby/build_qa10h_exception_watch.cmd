@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\qa10h-20261208 mkdir output\qa10h-20261208
set "qa_watch_name=qa-exception-watch"
if "%~1"=="final" set "qa_watch_name=qa-exception-watch-final"
if "%~1"=="scroll" set "qa_watch_name=qa-exception-watch-scroll"
if "%~1"=="party" set "qa_watch_name=qa-exception-watch-party"
if "%~1"=="ui" set "qa_watch_name=qa-exception-watch-ui"
if "%~1"=="plain" set "qa_watch_name=qa-exception-watch-plain"
cl /nologo /EHsc /std:c++14 /utf-8 /W4 tools\lobby\qa_exception_watch.cpp /Fo:output\qa10h-20261208\%qa_watch_name%.obj /Fe:output\qa10h-20261208\%qa_watch_name%.exe
exit /b %errorlevel%
