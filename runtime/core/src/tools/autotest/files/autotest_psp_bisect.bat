@echo off
rem port 12608 (PSP mode thread 12-25: full-screen flat olive noise in the PSP elevator, PS2 mode fine): which PSP switch
rem does it. The elevator spot in PSP mode on a renderer (vulkan default), once per switch with that ONE switch at its PS2
rem value, then once with all of them at PS2 (the control). Each run is under a minute after the shaders are built.
rem Results in autotest\bisect\: <switch>.png, <switch>_flat.txt (sho_autotest flat: FLAT = one colour over 90 %% of
rem the picture) and <switch>_lines.txt (the run's "[psp light] object" and "port 8301" lines), and bisect.txt (all flat lines).
rem   autotest_psp_bisect.bat [renderer]
setlocal EnableExtensions
set "AT=%~dp0"
set "AT=%AT:~0,-1%"
for %%I in ("%AT%\..") do set "GAME=%%~fI"
set "B=%~1"
if "%B%"=="" set "B=vulkan"
set "AUTOTEST_QUIET=1"
if not exist "%AT%\bisect" mkdir "%AT%\bisect"
> "%AT%\bisect\bisect.txt" echo PSP switch series (port 12608) on %B%: the switch at its PS2 value, then how flat the picture is
for %%S in (none psp_travis_model psp_character_models psp_monster_models psp_item_models psp_character_animations psp_textures psp_skydomes psp_rooms psp_lighting psp_effects psp_shadows flashlight psp_sounds psp_movies all) do call :one %%S
echo.
echo Done: %AT%\bisect\bisect.txt
start "" notepad "%AT%\bisect\bisect.txt"
goto :end

:one
set "SW=%~1"
set "AUTOTEST_PSP_OFF="
if /i not "%SW%"=="none" set "AUTOTEST_PSP_OFF=%SW%"
echo === PSP series: %SW% at its PS2 value ===
call "%AT%\autotest.bat" "%AT%\spots_psp_bisect.txt" %B% psp
set "R="
for /f "delims=" %%D in ('dir /b /ad /o-n "%AT%\runs\*_psp-%B%" 2^>nul') do if not defined R set "R=%AT%\runs\%%D"
if not defined R (>> "%AT%\bisect\bisect.txt" echo %SW%: no run folder & exit /b 0)
if exist "%R%\room_ho_1_elevator.png" (
    copy /y "%R%\room_ho_1_elevator.png" "%AT%\bisect\%SW%.png" >nul
    "%GAME%\debug\sho_autotest.exe" flat "%AT%\bisect\%SW%.png" > "%AT%\bisect\%SW%_flat.txt"
    for /f "usebackq delims=" %%L in ("%AT%\bisect\%SW%_flat.txt") do >> "%AT%\bisect\bisect.txt" echo %SW%: %%L
) else (>> "%AT%\bisect\bisect.txt" echo %SW%: no picture in %R%)
findstr /c:"[psp light] object" /c:"port 8301" "%R%\room_ho_1_elevator.log" > "%AT%\bisect\%SW%_lines.txt" 2>nul
exit /b 0

:end
set "AUTOTEST_PSP_OFF="
endlocal
