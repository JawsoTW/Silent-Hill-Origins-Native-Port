@echo off
rem port 2205/2206: ask Windows again to trust this PC's own build certificate (build.bat asks once by itself; see
rem tools\trust_signing_cert.ps1). Windows shows "Do you want to install this certificate?": Yes trusts it.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0trust_signing_cert.ps1"
if not "%NOPAUSE%"=="1" pause
