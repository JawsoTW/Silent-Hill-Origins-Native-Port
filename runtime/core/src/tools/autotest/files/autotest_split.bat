@echo off
rem port 12602 (12-24: "For #3 we have had split renders before like librw and PS2Recomp. We can use a similar
rem method for that", "Limit fps to 30 fps ... Especially after split renderers"): THE RENDERER SPLIT CHECK.
rem The same spots run on OPENGL and then on another renderer (30 fps, as every test run). At each spot the frame after
rem the picture has every draw checked (the pixels it changed). Then, per spot, in the second run's folder:
rem   <id>_split.png     left half OPENGL, right half the other renderer (the old split view)
rem   <id>_drawdiff.txt  the two lists of draws lined up: the draw one renderer left out or left less of (missing or
rem                      see-through models), draws only one made, and lined-up draws whose state differs
rem
rem   autotest_split.bat [renderer] [list]     renderer d3d9 (default) or vulkan; list spots_split.txt (default)
rem About 5 minutes a spot on each renderer. Leave the machine alone while it runs.
setlocal EnableExtensions
set "AT=%~dp0"
set "AT=%AT:~0,-1%"
for %%I in ("%AT%\..") do set "GAME=%%~fI"
set "B=%~1"
if "%B%"=="" set "B=d3d9"
set "SL=%~2"
if "%SL%"=="" set "SL=spots_split.txt"
if not exist "%SL%" if exist "%AT%\%SL%" set "SL=%AT%\%SL%"
for %%I in ("%SL%") do set "SL=%%~fI"
if not exist "%SL%" (echo autotest_split: no spot list %SL% & goto :end)
if not exist "%GAME%\debug\sho_autotest.exe" (echo autotest_split: no debug\sho_autotest.exe & goto :end)
set "PS2X_12600_ON=1"
set "AUTOTEST_QUIET=1"
echo SPLIT CHECK: %SL% on opengl, then on %B%
call "%AT%\autotest.bat" "%SL%" opengl
set "RA="
for /f "delims=" %%D in ('dir /b /ad /o-n "%AT%\runs\*_opengl" 2^>nul') do if not defined RA set "RA=%AT%\runs\%%D"
call "%AT%\autotest.bat" "%SL%" %B%
set "RB="
for /f "delims=" %%D in ('dir /b /ad /o-n "%AT%\runs\*_%B%" 2^>nul') do if not defined RB set "RB=%AT%\runs\%%D"
if not defined RA (echo autotest_split: no opengl run folder & goto :end)
if not defined RB (echo autotest_split: no %B% run folder & goto :end)
> "%RB%\split.txt" echo split check: A = %RA% (opengl), B = %RB% (%B%)
for /f "usebackq eol=# tokens=1" %%S in ("%SL%") do call :one %%S
rem port 12605: the split checks (fix_checks_split.txt) on the lined-up draw lists -> split_fixcheck.txt
if exist "%AT%\fix_checks_split.txt" "%GAME%\debug\sho_autotest.exe" fixcheck "%SL%" "%RB%" "%AT%\fix_checks_split.txt" "%RB%" split_fixcheck >> "%RB%\split.txt"
echo.
echo Done. Per spot in %RB%: _split.png and _drawdiff.txt (summary in split.txt, checks in split_fixcheck.txt)
if exist "%RB%\split.txt" start "" notepad "%RB%\split.txt"
goto :end

:one
set "ID=%~1"
if exist "%RA%\%ID%.png" if exist "%RB%\%ID%.png" "%GAME%\debug\sho_autotest.exe" split "%RA%\%ID%.png" "%RB%\%ID%.png" "%RB%\%ID%_split.png" >nul
if exist "%RA%\%ID%_draws.txt" if exist "%RB%\%ID%_draws.txt" (
    >> "%RB%\split.txt" echo %ID%:
    "%GAME%\debug\sho_autotest.exe" drawdiff "%RA%\%ID%_draws.txt" "%RB%\%ID%_draws.txt" "%RB%\%ID%_drawdiff.txt" >> "%RB%\split.txt"
) else (>> "%RB%\split.txt" echo %ID%: no draw check on one of the two runs)
exit /b 0

:end
endlocal
