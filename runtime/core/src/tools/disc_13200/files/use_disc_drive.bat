@echo off
rem port 13200: play from the Silent Hill Origins (US) disc in the PC's DVD drive instead of an .iso.
rem   disc\use_disc_drive.bat        the first drive with the game disc in it (kept as iso=drive in sho_pc.ini)
rem   disc\use_disc_drive.bat D:     that drive (kept as iso=D:)
rem Back to an image: play.bat, or the launcher's Disc page (Choose Disc Image...). Nothing is copied or changed.
setlocal
cd /d "%~dp0.."
if not exist "sho.exe" (
  echo sho.exe isn't in %CD%: run build.bat once first.
  pause
  exit /b 9
)
set "DRIVE=%~1"
if not defined DRIVE set "DRIVE=drive"
echo Looking for the Silent Hill Origins disc in %DRIVE% ...
"sho.exe" --set-disc %DRIVE%
set "RC=%ERRORLEVEL%"
if "%RC%"=="0" (
  echo The game now plays from the disc drive. Start it as usual.
) else (
  echo The disc drive wasn't used. The game keeps the disc it had.
)
pause
exit /b %RC%
