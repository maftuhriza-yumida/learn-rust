@echo off
cd /d "%~dp0"
echo Membuka Ferris Learn...
start "" "http://localhost:7878/"
node server.js
pause
