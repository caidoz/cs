@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist output\qa-autonomous-5h-20261207\exception-fixture mkdir output\qa-autonomous-5h-20261207\exception-fixture
cl /nologo /EHsc /std:c++14 /utf-8 tools\lobby\qa_exception_fixture.cpp /Fo:output\qa-autonomous-5h-20261207\exception-fixture\fixture.obj /Fe:output\qa-autonomous-5h-20261207\exception-fixture\cs.qa5h.asan.exe
exit /b %errorlevel%
