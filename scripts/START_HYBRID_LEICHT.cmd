@echo off
setlocal
call "%~dp0START_GENESIS_FLIGHT.cmd" --bounces=1 %*
exit /b %errorlevel%
