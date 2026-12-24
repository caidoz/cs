@echo off
setlocal
set CS_WINDOW_HEIGHT=1408
set CS_MERGE_REVIEW_HEIGHT=1408
pushd "%~dp0Resources"
"%~dp0proj.win32\Debug.win32\cs-skills-complete-20261224.frozen.exe"
popd
