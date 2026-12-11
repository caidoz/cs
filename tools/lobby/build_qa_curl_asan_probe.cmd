@echo off
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /MDd /Zi /Od /I cocos2d\external\curl\include\win32 tools\lobby\qa_curl_asan_probe.cpp cocos2d\external\curl\prebuilt\win32\libcurl.lib /Fo:output\qa8h-20261209\curl-regular.obj /Fe:proj.win32\Debug.win32\qa-curl-regular.exe /Fd:output\qa8h-20261209\curl-regular.pdb /link /INCREMENTAL:NO
if errorlevel 1 exit /b 1
cl /nologo /EHsc /std:c++14 /MDd /Zi /Od /fsanitize=address /I cocos2d\external\curl\include\win32 tools\lobby\qa_curl_asan_probe.cpp cocos2d\external\curl\prebuilt\win32\libcurl.lib /Fo:output\qa8h-20261209\curl-asan.obj /Fe:proj.win32\Debug.win32\qa-curl-asan.exe /Fd:output\qa8h-20261209\curl-asan.pdb /link /INCREMENTAL:NO /LARGEADDRESSAWARE /INFERASANLIBS
exit /b %errorlevel%
