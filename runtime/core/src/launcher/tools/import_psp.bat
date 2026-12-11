@echo off
rem port 7920: Import PSP Files from the game folder alone (build\pc). Everything it uses is in this tools folder
rem   (psp_tool.exe, put here by build.bat with this file): no Python, no PowerShell, nothing from the project folder.
rem   The launcher's Import PSP Files / Rebuild PSP Files / Choose PSP Copy... run it in its own window.
rem   tools\import_psp.bat                  the PSP copy already known (psp_iso= in sho_pc.ini, or a PSP .iso in
rem                                         gamedata or gamedata\psp)
rem   tools\import_psp.bat <psp .iso>       that one (you can also drop the .iso on this file); kept as psp_iso=
rem   tools\import_psp.bat [...] --force    build everything again
rem   No PSP copy found: it says so and ends with 4 (the launcher then opens its own Open dialog for the .iso).
rem   Each step shows on screen as "[N/5] name  time" (as build.bat); the full output goes to logs\psp_import.log.
rem   Everything goes to gamedata\psp\ (SH_psp_v2.pak, psp_lighting.txt, psp_room_light.bin, movies\). Nothing on
rem   either disc image is changed.
setlocal
cd /d "%~dp0"
for %%p in ("%~dp0..") do set "PC=%%~fp"
set "PT=%~dp0psp_tool.exe"
if not exist "%PC%\logs" mkdir "%PC%\logs"
set "LOG=%PC%\logs\psp_import.log"
echo sho-origins-native PSP import started %DATE% %TIME%> "%LOG%"
if exist "%PT%" goto have_tool
echo psp_tool.exe isn't in %~dp0: run build.bat once first.
goto done_fail
:have_tool
echo psp_tool: %PT%>> "%LOG%"
echo game folder: %PC%>> "%LOG%"
set "PSP="
set "FORCE="
:args
if "%~1"=="" goto args_done
rem --pick (the old launcher's): ignored, the launcher asks with its own Open dialog now
if /i "%~1"=="--force" (set "FORCE=--force") else if /i not "%~1"=="--pick" (set "PSP=%~f1")
shift
goto args
:args_done

echo [1/5] Finding the PS2 disc and the PSP copy
set "ARG="
if defined PSP set ARG="%PSP%"
"%PT%" --pc "%PC%" --find %ARG% >> "%LOG%" 2>&1
set "RC=%ERRORLEVEL%"
findstr /l /b /c:"[import] " "%LOG%"
if "%RC%"=="4" goto none
if "%RC%"=="2" echo       That file isn't the Silent Hill Origins PSP disc image: see %LOG%
if not "%RC%"=="0" goto done_fail

rem psp_tool.exe makes steps 2-5 itself, each shown as "[N/5] name  time" like build.bat, the rest in the log
"%PT%" --pc "%PC%" %FORCE% --steps "%LOG%" || goto done_fail
echo IMPORT_FINISHED>> "%LOG%"
echo PSP files imported: start the game with launcher.exe or sho.exe ^(PC SETTINGS ^> PSP^).
if not "%NOPAUSE%"=="1" if not "%SHO_LAUNCHER%"=="1" pause
exit /b 0

:none
echo       No PSP copy found: drop your Silent Hill Origins PSP .iso on tools\import_psp.bat,
echo       or use the launcher's Choose PSP Copy... button.
echo PSP import: no PSP copy found>> "%LOG%"
if not "%NOPAUSE%"=="1" if not "%SHO_LAUNCHER%"=="1" pause
exit /b 4

:done_fail
echo PSP import FAILED: see %LOG%
if not "%NOPAUSE%"=="1" pause
exit /b 1
