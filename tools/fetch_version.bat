@echo off
setlocal
for /f "delims=" %%i in ('git describe --tags --always --dirty') do set "version=%%i"
if not defined version exit /b 1
echo STABLE_GIT_VERSION %version%
