@echo off
rem port 11001/11002 (12-19: catch bugs quicker): AUTOMATIC TEST RUN. Start it and walk away.
rem For each spot in a list, the game starts, New Game goes to that spot (LEVEL SELECT), waits there, saves a
rem picture and its log, and quits. Then the pictures are compared and the logs scanned. Reports open at the end.
rem
rem   autotest.bat [list] [renderer] [gs | psp]
rem     list      spots_quick.txt (default, ~45 min), rooms_all.txt (every room, ~4 h), spots_menus.txt, or your own;
rem               retest (port 11018): what the last run of this renderer flagged + spots_retest.txt
rem     renderer  opengl, d3d9, vulkan, or ini (default: whatever sho_pc.ini says). sho_pc.ini is backed up first and
rem               put back at the end (autotest\sho_pc.ini.before_autotest if the run was stopped half way).
rem     gs        OpenGL against the PS2's own GS picture of the same frame (the reference for wrong looks, not only
rem               changes). Runs slower: the GS draws too. Forces opengl.
rem     psp       port 11014 (12-20: "We also need a psp test"): the run in GRAPHICS MODE PSP (every PSP switch
rem               on, PSP flashlight and room lighting, as the launcher's PSP mode); needs Import PSP Files done once.
rem               Its own folders: runs\NNN_psp-<renderer>, good\psp-<renderer>.
rem
rem Results: autotest\runs\NNN\ (pictures, logs, compare.html, compare.txt, scan.txt).
rem The reference: autotest\good\<renderer>\ = the last run you marked good with autotest_mark_good.bat NNN.
rem DIRECTX 9 and VULKAN runs are also compared against autotest\good\opengl\.
rem Needs the debug tools (debug\sho_debug.dll and debug\sho_autotest.exe: a normal build has them).
setlocal EnableExtensions
set "AT=%~dp0"
set "AT=%AT:~0,-1%"
for %%I in ("%AT%\..") do set "GAME=%%~fI"
set "LIST=%~1"
if "%LIST%"=="" set "LIST=spots_quick.txt"
if not exist "%LIST%" if exist "%AT%\%LIST%" set "LIST=%AT%\%LIST%"
set "API=%~2"
if "%API%"=="" set "API=ini"
set "GS=%~3"
if /i "%API%"=="gs" (set "GS=gs" & set "API=opengl")
if /i "%GS%"=="gs" set "API=opengl"
rem port 11014: "psp" as the third word = the run in PSP mode (not with gs: the GS picture is the PS2's)
set "MODE="
if /i "%GS%"=="psp" (set "MODE=psp" & set "GS=")
rem port 12604 (PSP mode thread 12-24: check the PSP GEOMETRY props fixes 9800-9803): "pspgeo" = the PSP run with
rem psp_geometry=1 and psp_rooms=0 (GEOMETRY = props mode; ROOMS would override it). Folders runs\NNN_pspgeo-<renderer>
set "GEO="
if /i "%GS%"=="pspgeo" (set "MODE=psp" & set "GEO=1" & set "GS=")
rem port 11012 (12-20: "Are they separated per run type?"): "ini" becomes the renderer sho_pc.ini names (OpenGL when
rem it names none, as the game does; d3d12 draws with VULKAN), so every run is named and compared by its real renderer
if /i "%API%"=="ini" (
    set "API=opengl"
    if exist "%GAME%\sho_pc.ini" for /f "usebackq tokens=1,* delims==" %%A in ("%GAME%\sho_pc.ini") do if /i "%%A"=="graphics_api" set "API=%%B"
)
rem port 11013: only the first word (the ini line can go on with a "# ..." note after the value)
for /f "tokens=1 delims=#	 " %%W in ("%API%") do set "API=%%W"
if /i "%API%"=="d3d12" set "API=vulkan"
rem port 11014: what the run is compared and kept as: the renderer, or psp-<renderer>
set "KIND=%API%"
if defined MODE set "KIND=psp-%API%"
if defined GEO set "KIND=pspgeo-%API%"
rem port 11018 (12-20: test only the rooms that need it, "pretty clever if it checks the previous run file"): the
rem list "retest" = the spots the last run of this kind (renderer, PSP or not) had something to look at, plus the spots
rem in autotest\spots_retest.txt (added by hand), each once. autotest_retest.bat starts it
if /i "%LIST%"=="retest" (call :retest & if not defined LIST goto :end)
set "SCRIPT=%AT%\spot.txt"
echo %LIST% | find /i "menus" >nul && set "SCRIPT=%AT%\spot_menus.txt"

if not exist "%GAME%\sho.exe" (echo autotest: no sho.exe in %GAME% & goto :end)
if not exist "%GAME%\debug\sho_debug.dll" (echo autotest: no debug\sho_debug.dll: the test switches need it & goto :end)
if not exist "%LIST%" (echo autotest: no spot list %LIST% & goto :end)
rem port 11006: the list by its full path (a double-click starts here, but the spots are read after pushd to the game folder)
for %%I in ("%LIST%") do set "LIST=%%~fI"

rem the run's folder: runs\001, runs\002 ...
set /a N=1
:nextdir
set "NN=00%N%"
set "NN=%NN:~-3%"
if exist "%AT%\runs\%NN%" (set /a N+=1 & goto :nextdir)
if exist "%AT%\runs\%NN%_*" (set /a N+=1 & goto :nextdir)
rem port 11012: the folder says the renderer: runs\007_vulkan, runs\008_opengl_gs ...
set "OUT=%AT%\runs\%NN%_%KIND%"
if /i "%GS%"=="gs" set "OUT=%OUT%_gs"
mkdir "%OUT%"
copy /y "%LIST%" "%OUT%\list.txt" >nul
> "%OUT%\run.txt" echo list=%LIST%
>> "%OUT%\run.txt" echo renderer=%API%
>> "%OUT%\run.txt" echo gs=%GS%
>> "%OUT%\run.txt" echo mode=%MODE%
>> "%OUT%\run.txt" echo kind=%KIND%
if exist "%GAME%\sho.exe" for %%F in ("%GAME%\sho.exe") do echo sho_exe=%%~tF %%~zF>> "%OUT%\run.txt"

rem the renderer: sho_pc.ini's graphics_api line for the run (backed up, put back at the end)
set "INI=%GAME%\sho_pc.ini"
set "RESTORE="
rem port 11016 (12-20, the build thread: a run stopped half way leaves sho_pc.ini on the test settings, and the next run
rem backed THOSE up over the player's own): an unfinished run's backup is put back first, then backed up again as usual
if exist "%AT%\sho_pc.ini.before_autotest" if exist "%INI%" (copy /y "%AT%\sho_pc.ini.before_autotest" "%INI%" >nul & echo autotest: the settings from before an unfinished test run were put back first)
if /i not "%API%"=="ini" if exist "%INI%" (
    copy /y "%INI%" "%AT%\sho_pc.ini.before_autotest" >nul
    set "RESTORE=1"
    findstr /v /b /i /c:"graphics_api=" /c:"fps_limit=" "%AT%\sho_pc.ini.before_autotest" > "%INI%"
    >> "%INI%" echo graphics_api=%API%
    rem port 12602 (12-24: "Limit fps to 30 fps. So it's easier to run", "Especially after split renderers")
    >> "%INI%" echo fps_limit=30
)
rem port 11014: PSP mode = the launcher's GRAPHICS MODE PSP lines (sho_launcher.cpp kGfxPresets "PSP"); the old lines
rem of those settings are taken out first. sho_pc.ini is put back at the end as above.
if defined MODE (if defined RESTORE (call :pspini) else (echo autotest: no sho_pc.ini to set PSP mode in & goto :end))
if defined MODE call :pspcheck

echo.
echo AUTOMATIC TEST RUN %NN%: %LIST%, renderer %API% %GS% %MODE%
echo Results go to %OUT%
echo Don't touch the game window while it runs (the controller and keyboard are ignored anyway).
echo.

set "PS2X_PAD_SCRIPT=%SCRIPT%"
rem port 11011: 10 minutes a spot at most (a room's cutscenes are waited out now)
set "PS2X_RUN_SECONDS=600"
set "PS2X_SHOT_DIR=%OUT%"
rem port 11005 (12-19: "during the test you should be immortal, you will die in a lot of places"): god mode
rem (debug DLL, PS2X_GOD) and port 11004's stale texture check (OpenGL: each drawn texture's GPU copy against the
rem game's current picture, logged as STALE in scan.txt)
set "PS2X_GOD=1"
set "PS2X_11004_ON=1"
rem port 12600: the frame recorder (the last 300 frames' draws, files and sounds; logs\rec12600_*.txt on a slow frame,
rem a script's record step and the end; each spot's go to <id>_rec12600_*.txt). PS2X_12600_OFF=1 before the run: off
if not defined PS2X_12600_OFF set "PS2X_12600_ON=1"
rem port 12607: straight to the spot after the shaders are built: movies that don't loop (the logos, story movies) end
rem after 2 s. AUTOTEST_MOVIES=1 (or PS2X_12607_OFF=1): they play out
if not defined AUTOTEST_MOVIES set "PS2X_12607_FAST=1"
if /i "%GS%"=="gs" (set "PS2X_LIBRW_ALONE=0") else (set "PS2X_LIBRW_ALONE=")
pushd "%GAME%"
for /f "usebackq eol=# tokens=1,2" %%S in ("%LIST%") do call :spot %%S %%T
popd

if defined RESTORE copy /y "%AT%\sho_pc.ini.before_autotest" "%INI%" >nul && del "%AT%\sho_pc.ini.before_autotest"

echo.
echo Checking the pictures and logs ...
set "TOOL=%GAME%\debug\sho_autotest.exe"
"%TOOL%" scan "%OUT%\list.txt" "%OUT%" "%AT%\log_patterns.txt" "%OUT%"
rem port 12601: a check for every confirmed fix (fix_checks.txt -> fixcheck.txt), and the log lines of every confirmed
rem fix this run wrote (confirmed_fixes.txt -> fix_seed.txt, to add checks from)
if exist "%AT%\fix_checks.txt" "%TOOL%" fixcheck "%OUT%\list.txt" "%OUT%" "%AT%\fix_checks.txt" "%OUT%"
if exist "%AT%\confirmed_fixes.txt" "%TOOL%" fixseed "%OUT%\list.txt" "%OUT%" "%AT%\confirmed_fixes.txt" "%OUT%\fix_seed.txt" >nul
if /i "%GS%"=="gs" (
    "%TOOL%" compare "%OUT%\list.txt" "%OUT%" "%OUT%" "%OUT%" gs
) else (
    set "REF=%AT%\good\%KIND%"
    if exist "%AT%\good\%KIND%" ("%TOOL%" compare "%OUT%\list.txt" "%OUT%" "%AT%\good\%KIND%" "%OUT%") else (echo No good run marked yet for %KIND%: autotest_mark_good.bat %NN% makes this run the reference.)
)
rem port 11014: a PSP run is compared with the good OpenGL PSP pictures (good\psp-opengl), a PS2 one with good\opengl
set "GLREF=opengl"
if defined MODE set "GLREF=psp-opengl"
if /i not "%GS%"=="gs" if /i not "%API%"=="opengl" if /i not "%API%"=="ini" if exist "%AT%\good\%GLREF%" (
    mkdir "%OUT%\vs_opengl" 2>nul
    "%TOOL%" compare "%OUT%\list.txt" "%OUT%" "%AT%\good\%GLREF%" "%OUT%\vs_opengl"
)
echo.
if exist "%OUT%\stalls.txt" (echo Stalled spots, closed by the test ^(port 12611^):& type "%OUT%\stalls.txt")
echo Done. Reports: %OUT%\scan.txt, %OUT%\fixcheck.txt and %OUT%\compare.html
rem (port 12602: AUTOTEST_QUIET=1, as autotest_split.bat sets: the reports aren't opened)
if not defined AUTOTEST_QUIET if exist "%OUT%\compare.html" start "" "%OUT%\compare.html"
if not defined AUTOTEST_QUIET if exist "%OUT%\scan.txt" start "" notepad "%OUT%\scan.txt"
goto :end

:spot
set "ID=%~1"
rem port 11005: a spot's own script (list line: <id> <script>.txt [pictures along the way]), else the list's
set "PS2X_PAD_SCRIPT=%SCRIPT%"
if /i "%~x2"==".txt" if exist "%AT%\%~2" set "PS2X_PAD_SCRIPT=%AT%\%~2"
echo [%time%] %ID%
set "PS2X_LEVEL_SELECT=%ID%"
set "PS2X_SHOT_NAME=%ID%"
set "PS2X_SWEEP_OUT=%OUT%\%ID%_result.txt"
del /q "%GAME%\logs\sho_burst_01_00_librw.png" "%GAME%\logs\sho_burst_01_00_librw.txt" "%GAME%\logs\sho_burst_01_00_gs.png" 2>nul
del /q "%GAME%\logs\rec12600_*.txt" 2>nul
rem port 12611 (12-25: "check on the tests ... so that you can close the app when it is stalled"): sho_autotest
rem starts the game and closes it when its log stops, its watchdog says no frame for 30 s, its window stops answering
rem for 60 s or it runs 3 minutes over; the stall goes into the log and stalls.txt, and the next spot goes on.
rem AUTOTEST_NO_WATCH=1 (or PS2X_12611_OFF=1): the game is started straight as before
set "WATCH=1"
if defined AUTOTEST_NO_WATCH set "WATCH="
if "%PS2X_12611_OFF%"=="1" set "WATCH="
if not exist "%GAME%\debug\sho_autotest.exe" set "WATCH="
if defined WATCH (
    "%GAME%\debug\sho_autotest.exe" run "%GAME%\logs\sho_run.log" %PS2X_RUN_SECONDS% "%GAME%\sho.exe"
    if errorlevel 3 if not errorlevel 4 >> "%OUT%\stalls.txt" echo %ID%: stalled, the test closed the game ^(see %ID%.log, last line^)
) else (
    "%GAME%\sho.exe"
)
copy /y "%GAME%\logs\sho_run.log" "%OUT%\%ID%.log" >nul
if exist "%GAME%\logs\sho_burst_01_00_librw.png" move /y "%GAME%\logs\sho_burst_01_00_librw.png" "%OUT%\%ID%_librw.png" >nul
if exist "%GAME%\logs\sho_burst_01_00_gs.png" move /y "%GAME%\logs\sho_burst_01_00_gs.png" "%OUT%\%ID%_gs.png" >nul
for %%R in ("%GAME%\logs\rec12600_*.txt") do move /y "%%~fR" "%OUT%\%ID%_%%~nxR" >nul
if not exist "%OUT%\%ID%.png" echo     no picture taken (see scan.txt)
exit /b 0

:retest
rem port 11018: the newest runs\NNN_<kind> folder, scanned again with today's patterns into autotest\retest_from\
set "LIST=%AT%\retest_now.txt"
set "PAT=%KIND%"
if /i "%GS%"=="gs" set "PAT=%KIND%_gs"
set "PREV="
for /f "delims=" %%D in ('dir /b /ad /o-n "%AT%\runs\*_%PAT%" 2^>nul') do if not defined PREV set "PREV=%AT%\runs\%%D"
if not exist "%GAME%\debug\sho_autotest.exe" (echo autotest: no debug\sho_autotest.exe for the retest list & set "LIST=" & exit /b 0)
mkdir "%AT%\retest_from" 2>nul
del /q "%AT%\retest_from\retest.txt" 2>nul
if defined PREV if exist "%PREV%\list.txt" "%GAME%\debug\sho_autotest.exe" scan "%PREV%\list.txt" "%PREV%" "%AT%\log_patterns.txt" "%AT%\retest_from" >nul
if defined PREV (echo Retest: the spots %PREV% had something to look at, plus spots_retest.txt) else (echo Retest: no earlier %PAT% run yet, so spots_retest.txt only)
"%GAME%\debug\sho_autotest.exe" merge "%LIST%" "%AT%\retest_from\retest.txt" "%AT%\spots_retest.txt"
if errorlevel 3 (echo Nothing to retest: the last %PAT% run had nothing to look at and spots_retest.txt is empty. & set "LIST=")
exit /b 0

:pspini
rem port 11014: the PSP mode lines (the 15 PSP switches on, flashlight psp, shadows as the PS2's, no softening, room lighting psp)
findstr /v /b /i /c:"graphics_api=" /c:"fps_limit=" /c:"psp_sounds=" /c:"ps2_fixes=" /c:"psp_geometry=" /c:"psp_lighting=" /c:"psp_effects=" /c:"psp_rooms=" /c:"psp_shadows=" /c:"psp_item_models=" /c:"psp_movies=" /c:"psp_character_models=" /c:"psp_skydomes=" /c:"psp_textures=" /c:"psp_travis_model=" /c:"psp_monster_models=" /c:"psp_character_animations=" /c:"flashlight=" /c:"shadow_resolution=" /c:"shadow_distance=" /c:"ps2_softening=" /c:"room_lighting=" "%AT%\sho_pc.ini.before_autotest" > "%INI%"
>> "%INI%" echo graphics_api=%API%
>> "%INI%" echo fps_limit=30
rem port 12608 (PSP mode thread 12-25: find which PSP switch makes the flat olive noise in the elevator): AUTOTEST_PSP_OFF=<switch>
rem puts that one switch at its PS2 value (psp_rooms also puts psp_geometry at 0; flashlight = flashlight ps2; all = every
rem switch here and the flashlight PS2, the control run). autotest_psp_bisect.bat runs them one by one.
for %%K in (psp_sounds ps2_fixes psp_geometry psp_lighting psp_effects psp_rooms psp_shadows psp_item_models psp_movies psp_character_models psp_skydomes psp_textures psp_travis_model psp_monster_models psp_character_animations) do if not "%GEO%%%K"=="1psp_rooms" call :pspkey %%K
if defined GEO >> "%INI%" echo psp_rooms=0
set "FL=psp"
if /i "%AUTOTEST_PSP_OFF%"=="flashlight" set "FL=ps2"
if /i "%AUTOTEST_PSP_OFF%"=="all" set "FL=ps2"
>> "%INI%" echo flashlight=%FL%
if defined AUTOTEST_PSP_OFF >> "%OUT%\run.txt" echo psp_off=%AUTOTEST_PSP_OFF%
>> "%INI%" echo shadow_resolution=ps2
>> "%INI%" echo shadow_distance=original
>> "%INI%" echo ps2_softening=off
>> "%INI%" echo room_lighting=psp
exit /b 0

:pspkey
rem port 12608: one PSP switch line: 1, or 0 when AUTOTEST_PSP_OFF names it (psp_geometry too with psp_rooms; ps2_fixes stays 1)
set "V=1"
if /i "%AUTOTEST_PSP_OFF%"=="%~1" set "V=0"
if /i "%AUTOTEST_PSP_OFF%_%~1"=="psp_rooms_psp_geometry" set "V=0"
if /i "%AUTOTEST_PSP_OFF%"=="all" if /i not "%~1"=="ps2_fixes" set "V=0"
>> "%INI%" echo %~1=%V%
exit /b 0

:pspcheck
rem port 11014: as the launcher's Play: tools\psp_check.bat makes the PSP data file when it is missing or out of date
rem (ends at once when it is current; a full build takes a while, once)
if not exist "%GAME%\tools\psp_check.bat" (echo autotest: no tools\psp_check.bat: the PSP data file isn't checked & exit /b 0)
echo Checking the PSP data file (tools\psp_check.bat) ...
call "%GAME%\tools\psp_check.bat" --quick
if errorlevel 1 (echo autotest: psp_check.bat ended with %errorlevel%: PSP files may be missing ^(Import PSP Files in the launcher^))
>> "%OUT%\run.txt" echo psp_check=%errorlevel%
exit /b 0

:end
endlocal
