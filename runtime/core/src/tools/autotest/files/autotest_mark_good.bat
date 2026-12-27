@echo off
rem port 11002: make an automatic test run the reference ("good") for its renderer:
rem   autotest_mark_good.bat NNN      (the run's folder number in autotest\runs, e.g. 7 or 007; port 11012: folders
rem                                    are named NNN_<renderer>, e.g. 007_vulkan, and either name works)
rem Its pictures are copied to autotest\good\<renderer>\ (the old good pictures of the same spots are replaced;
rem spots not in this run keep theirs). Later runs with that renderer are compared against them. Port 11012: the
rem pictures a spot takes along the way (<id>_<name>.png, e.g. the elevator ride's) are copied too.
setlocal EnableExtensions
set "AT=%~dp0"
set "AT=%AT:~0,-1%"
if "%~1"=="" (echo usage: autotest_mark_good.bat NNN & goto :end)
set "NN=00%~1"
set "NN=%NN:~-3%"
set "RUN=%AT%\runs\%~1"
if not exist "%RUN%\run.txt" set "RUN=%AT%\runs\%NN%"
if not exist "%RUN%\run.txt" for /d %%D in ("%AT%\runs\%NN%_*") do set "RUN=%%D"
if not exist "%RUN%\run.txt" (echo autotest: no run %~1 in %AT%\runs & goto :end)
set "API="
for /f "usebackq tokens=1,* delims==" %%A in ("%RUN%\run.txt") do if /i "%%A"=="renderer" set "API=%%B"
rem port 11014: a PSP run is kept as psp-<renderer> (run.txt kind=)
for /f "usebackq tokens=1,* delims==" %%A in ("%RUN%\run.txt") do if /i "%%A"=="kind" set "API=%%B"
if /i "%API%"=="ini" (echo This run used sho_pc.ini's renderer. Which one was it? & set /p "API=opengl, d3d9 or vulkan: ")
if "%API%"=="" goto :end
mkdir "%AT%\good\%API%" 2>nul
set /a COUNT=0
for /f "usebackq eol=# tokens=1,*" %%S in ("%RUN%\list.txt") do call :spot %%S %%T
echo Run %RUN%'s %COUNT% pictures are now the good %API% pictures (%AT%\good\%API%).
goto :end

:spot
set "ID=%~1"
call :one "%ID%"
:next
shift
if "%~1"=="" exit /b 0
call :one "%ID%_%~1"
goto :next

:one
if exist "%RUN%\%~1.png" (copy /y "%RUN%\%~1.png" "%AT%\good\%API%\%~1.png" >nul & set /a COUNT+=1)
exit /b 0

:end
endlocal
