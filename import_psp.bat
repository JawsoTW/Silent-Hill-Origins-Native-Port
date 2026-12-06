@echo off
rem Import PSP Files (port 3010): builds the files the PC SETTINGS > PSP options need from your PSP copy of the game.
rem   import_psp.bat                  the PSP copy already known (psp_iso= in build\pc\sho_pc.ini, or a PSP .iso in
rem                                   build\pc\gamedata); none found: a window asks for the .iso
rem   import_psp.bat <psp .iso>       that one (you can also drop the .iso on this file); kept as psp_iso=
rem   import_psp.bat --pick           always ask for the .iso (launcher.exe's Choose PSP Copy...)
rem   import_psp.bat [...] --force    build everything again
rem   Each step shows on screen as "[N/5] name  time" (tools\run_step.py, like build.bat); the full output goes to
rem   build\psp_import.log. Port 3305: everything goes to build\pc\gamedata\psp\ (SH_psp_v2.pak, psp_lighting.txt,
rem   psp_room_light.bin, movies\; the PSP .iso can go there too).
rem   Nothing on either disc image is changed. Port 3302: the PSP options are all in psp\SH_psp_v2.pak, so changing
rem   one never needs a rebuild (only a restart of the game).
rem   Port 3500: everything is done by build\pc\psp_tool.exe (built by build.bat next to launcher.exe), so no Python is
rem   needed; its files are the Python tools' byte for byte. Only while psp_tool.exe isn't built yet the Python tools
rem   in tools\psp run as before (tools\psp\python.bat).
setlocal
cd /d "%~dp0"
if not exist build mkdir build
set "LOG=build\psp_import.log"
echo sho-origins-native PSP import started %DATE% %TIME%> "%LOG%"
set "PT=build\pc\psp_tool.exe"
if exist "%PT%" goto have_tool
set "PT="
call tools\psp\python.bat || (echo No Python found and build\pc\psp_tool.exe isn't built: run build.bat once first. & goto done_fail)
echo python: %PY%>> "%LOG%"
:have_tool
if defined PT echo psp_tool: %PT%>> "%LOG%"
set "PSP="
set "FORCE="
set "PICK="
:args
if "%~1"=="" goto args_done
if /i "%~1"=="--force" (set "FORCE=--force") else if /i "%~1"=="--pick" (set "PICK=1") else (set "PSP=%~f1")
shift
goto args
:args_done
if not defined PT set STEP="%PY%" tools\run_step.py %LOG%

echo [1/5] Finding the PS2 disc and the PSP copy
set "RC=4"
if not defined PICK call :find
if not "%RC%"=="4" goto found
if not defined PICK echo       No PSP copy found: pick your Silent Hill Origins PSP .iso
set "PSP="
for /f "delims=" %%f in ('powershell -NoProfile -Command "Add-Type -AssemblyName System.Windows.Forms; $d = New-Object System.Windows.Forms.OpenFileDialog; $d.Title = 'Silent Hill Origins (PSP) disc image'; $d.Filter = 'PSP disc image (*.iso)|*.iso|All files (*.*)|*.*'; if ($d.ShowDialog() -eq 'OK') { $d.FileName }"') do set "PSP=%%f"
if not defined PSP (echo       Nothing picked. & goto done_fail)
call :find
:found
findstr /l /b /c:"[import] " "%LOG%"
if not "%RC%"=="0" goto done_fail

rem port 3500: psp_tool.exe makes steps 2-5 itself, each shown as "[N/5] name  time" like build.bat, the rest in the log
if not defined PT goto steps_python
"%PT%" %FORCE% --steps "%LOG%" || goto done_fail
goto steps_done
:steps_python
rem port 3302 / 3304: the sound, the bug fixes and every PSP option in one file, once (a setting never needs a
rem rebuild); about 25 minutes
%STEP% 2/5 "PSP sound, rooms, models and textures, every option (psp\SH_psp_v2.pak)" -- "%PY%" -u tools\psp\pak_v2.py auto %FORCE% || goto done_fail
%STEP% 3/5 "PSP lighting and effects (psp\psp_lighting.txt)" -- "%PY%" -u tools\psp\light_port.py auto %FORCE% || goto done_fail
%STEP% 4/5 "PSP cutscenes (psp\movies\STAT*.PSS, needs ffmpeg)" -- "%PY%" -u tools\psp\movie_port.py auto %FORCE% || goto done_fail
%STEP% 5/5 "PSP room light for FLASHLIGHT = PSP (psp\psp_room_light.bin)" -- "%PY%" -u tools\psp\room_light_port.py auto %FORCE% || goto done_fail
:steps_done
echo IMPORT_FINISHED>> "%LOG%"
echo PSP files imported: start the game with play.bat ^(PC SETTINGS ^> PSP^).
if not "%NOPAUSE%"=="1" if not "%SHO_LAUNCHER%"=="1" pause
exit /b 0
:find
set "ARG="
if defined PSP set ARG="%PSP%"
if defined PT ("%PT%" --find %ARG% >> "%LOG%" 2>&1) else ("%PY%" -u tools\psp\psp_import.py --find %ARG% >> "%LOG%" 2>&1)
set "RC=%ERRORLEVEL%"
exit /b 0
:done_fail
echo PSP import FAILED: see %LOG%
if not "%NOPAUSE%"=="1" pause
exit /b 1
