@echo off
setlocal
call "%~dp0START_GENESIS_FLIGHT.cmd" --path-live %*
exit /b %errorlevel%
