@echo off
rem sho-decomp-clean: run the clean build from the game's disc image (.iso), no extracted files needed.
rem sho.exe started with no arguments finds everything next to it (port 1009, old 0073/0134):
rem   the disc: iso= in build\pc\sho_pc.ini, else build\pc\gamedata\*.iso, else it asks for one (and keeps it as iso=);
rem   port 7400 below: drop an .iso on play.bat to set it
rem   saves in build\pc\gamedata\saves, log build\pc\logs\recomp_run.log (F9 captures there too)
rem port 3010: first tools\psp\psp_import.py --quick, port 3302: builds the
rem   PSP data file, build\pc\gamedata\psp\SH_psp_v2.pak, when it's missing or a disc or the tools changed, never for a PSP setting
rem   (those need only a restart); otherwise it takes a moment. import_psp.bat imports a PSP copy. Skipped when no
rem   Python is found.
cd /d "%~dp0"
if not exist build\pc\sho.exe (echo build\pc\sho.exe isn't built yet: run build.bat first. & pause & exit /b 1)
rem port 7400: the game disc, made easy:
rem   drop your .iso on play.bat (or: play.bat "D:\Games\Silent Hill Origins.iso"): it is checked to be Silent Hill
rem     Origins (US, SLUS_217.31) and kept as iso= in build\pc\sho_pc.ini, so next time a double-click is enough
rem   play.bat pick   choose another disc, then play (the launcher's Disc tab does it too)
rem   no disc kept yet and none in build\pc\gamedata: the Open dialog asks before anything else starts
rem   (sho.exe --set-disc / --pick-disc / --find-disc do the checking and asking, then quit)
if "%~1"=="" goto disc_find
if /i "%~1"=="pick" goto disc_pick
if /i "%~1"=="--pick-disc" goto disc_pick
echo Checking the disc %~nx1 ...
start "" /wait build\pc\sho.exe --set-disc "%~f1"
if errorlevel 1 goto disc_wrong
echo Disc kept: %~f1
goto disc_ok
:disc_wrong
echo That file isn't the Silent Hill Origins ^(US^) disc, so the disc wasn't changed.
goto disc_find
:disc_pick
start "" /wait build\pc\sho.exe --pick-disc
if errorlevel 1 echo No disc chosen: the game keeps the one it had.
:disc_find
start "" /wait build\pc\sho.exe --find-disc
if not errorlevel 1 goto disc_ok
echo.
echo No game disc chosen. Drop your Silent Hill Origins ^(US^) .iso on play.bat, or run play.bat again to choose it.
echo.
pause
exit /b 1
:disc_ok
rem port 3500: build\pc\psp_tool.exe does it (no Python); the Python tools only while it isn't built yet
rem port 7920: build\pc\tools\psp_check.bat (build\pc\tools\psp_tool.exe --quick), as the launcher's Play
if exist build\pc\tools\psp_check.bat if exist build\pc\tools\psp_tool.exe goto psp_tool
if exist tools\psp\psp_import.py call tools\psp\python.bat
if exist tools\psp\psp_import.py if defined PY "%PY%" -u tools\psp\psp_import.py --quick
goto play
:psp_tool
call build\pc\tools\psp_check.bat --quick
cd /d "%~dp0"
:play
start "" /wait build\pc\sho.exe
