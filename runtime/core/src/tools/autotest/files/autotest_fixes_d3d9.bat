@echo off
rem port 12601 (12-24: a check for every confirmed fix): the spots the fix checks need (spots_fixes.txt: the
rem STATUS box in a room and after the elevator ride, the room change's loading screen) on DIRECTX 9; the result is
rem fixcheck.txt in the run's folder (PASS / FAIL / NOT RUN per fix). About 15 minutes.
call "%~dp0autotest.bat" spots_fixes.txt d3d9
