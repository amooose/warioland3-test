@echo off
rem Play together: join the other player's game (port\docs\COOP.md).
rem   join.bat ADDRESS, or ADDRESS:PORT; without one it asks.
setlocal
set "HOST_ADDRESS=%~1"
if not defined HOST_ADDRESS set /p "HOST_ADDRESS=The host's address: "
if not defined HOST_ADDRESS exit /b 1
call "%~dp0play.bat" --join "%HOST_ADDRESS%"
endlocal
