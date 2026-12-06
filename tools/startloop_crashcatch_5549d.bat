@echo off
rem port 5549d (TEST): start the game N times under crashcatch.exe; a start that Windows kills leaves a full crash dump
rem and a stack text in build\pc\logs\crashcatch\. Each run ends itself after SECS seconds (the game is closed).
rem   tools\startloop_crashcatch_5549d.bat [exe name in build\pc, default sho.exe] [N, default 20] [SECS, default 30]
setlocal
set "EXE=%~1"
if "%EXE%"=="" set "EXE=sho.exe"
set "N=%~2"
if "%N%"=="" set "N=20"
set "SECS=%~3"
if "%SECS%"=="" set "SECS=30"
set "ROOT=%~dp0.."
set "OUT=%ROOT%\build\pc\logs\crashcatch"
if not exist "%OUT%" mkdir "%OUT%"
for /l %%i in (1,1,%N%) do call :one %%i
echo crashcatch: %N% starts of %EXE% done; crashes (if any) in %OUT%
exit /b 0
:one
echo crashcatch: start %1 of %N% (%EXE%)
start "" /b "%ROOT%\tools\crashcatch.exe" "%OUT%" "%ROOT%\build\pc\%EXE%"
timeout /t %SECS% /nobreak >nul
taskkill /im "%EXE%" /f >nul 2>nul
taskkill /im crashcatch.exe /f >nul 2>nul
timeout /t 2 /nobreak >nul
exit /b 0
