@echo off
setlocal
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build_mingw.ps1" %*
if errorlevel 1 pause
