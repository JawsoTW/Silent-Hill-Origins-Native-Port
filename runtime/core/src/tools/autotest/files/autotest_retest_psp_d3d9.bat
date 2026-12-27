@echo off
rem port 11018 (12-20: "make a bat like that for each renderer ... so it can be seperate"): the retest run on
rem DIRECTX 9 in PSP mode: the spots the last runs\NNN_psp-d3d9 run had something to look at, plus autotest\spots_retest.txt.
call "%~dp0autotest.bat" retest d3d9 psp
