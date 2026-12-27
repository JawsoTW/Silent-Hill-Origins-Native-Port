@echo off
rem port 13201: the disc read test. Reads every file on the Silent Hill Origins disc in the DVD drive, times it, and
rem   checks each file against your .iso when the game has one (iso= in sho_pc.ini). Then 200 random reads in SH.ARC,
rem   the way a room load reads. The list goes to logs\disc_read_test.txt. The game isn't started.
rem   disc\disc_read_test.bat            the first drive with the game disc in it (a full read: a few minutes)
rem   disc\disc_read_test.bat D:         that drive
rem   disc\disc_read_test.bat D: --quick only SYSTEM.CNF, SLUS_217.31 and the first 64 MB of SH.ARC
setlocal
cd /d "%~dp0.."
if not exist "sho.exe" (
  echo sho.exe isn't in %CD%: run build.bat once first.
  pause
  exit /b 9
)
"sho.exe" --disc-read-test %*
set "RC=%ERRORLEVEL%"
echo.
if "%RC%"=="0" echo Disc read test: all good.
if "%RC%"=="1" echo Disc read test: some reads failed or files differ. See logs\disc_read_test.txt
if "%RC%"=="2" echo Disc read test: no disc could be read. See the line above.
pause
exit /b %RC%
