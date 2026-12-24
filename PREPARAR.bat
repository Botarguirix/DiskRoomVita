@echo off
rem Doble clic: busca tu Disc Room de Steam y deja los archivos listos para copiar a la Vita.
set S=%~dp0tools\preparar\preparar.ps1
if not exist "%S%" set S=%~dp0preparar.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File "%S%" %*
echo.
pause
