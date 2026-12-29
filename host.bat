@echo off
rem Play together: start a game the other player can join (port\docs\COOP.md).
rem They need this computer's address, and its TCP port 27015 to be reachable.
rem For another port: host.bat 27020
setlocal
echo The other player joins with join.bat and one of these addresses, on the
echo same network (over the internet: your public address, and the port
echo forwarded to this computer):
ipconfig | findstr /c:"IPv4"
echo.
call "%~dp0play.bat" --host %*
endlocal
