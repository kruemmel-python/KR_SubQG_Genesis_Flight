@echo off
setlocal
call "%~dp0START_GENESIS_FLIGHT.cmd" --medium %*
exit /b %errorlevel%
