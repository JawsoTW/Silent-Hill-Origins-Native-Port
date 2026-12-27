@echo off
rem port 11018 (12-20: "make a bat like that for each renderer ... so it can be seperate"): the retest run on
rem VULKAN in PSP mode: the spots the last runs\NNN_psp-vulkan run had something to look at, plus autotest\spots_retest.txt.
call "%~dp0autotest.bat" retest vulkan psp
