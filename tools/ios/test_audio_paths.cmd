@echo off
setlocal EnableDelayedExpansion
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if not "!errorlevel!"=="0" exit /b 1
python tools\ios\project_audit.py --audio-routes output\ios-audit\audio-paths.tsv
if not "!errorlevel!"=="0" exit /b 1
for %%P in (1 3) do (
 cl /nologo /EHsc /std:c++14 /utf-8 /DCC_PLATFORM_IOS=1 /DCC_TARGET_PLATFORM=%%P tools\ios\test_audio_path.cpp /Fo:output\ios-audit\audio-path-%%P.obj /Fe:output\ios-audit\audio-path-%%P.exe
 if not "!errorlevel!"=="0" exit /b 1
 output\ios-audit\audio-path-%%P.exe output\ios-audit\audio-paths.tsv
 if not "!errorlevel!"=="0" exit /b 1
)
