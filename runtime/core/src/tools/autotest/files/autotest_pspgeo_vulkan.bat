@echo off
rem port 12604 (PSP mode thread 12-24): the PSP GEOMETRY props check on VULKAN: spots_pspgeo.txt with psp_geometry=1
rem and psp_rooms=0 (runs\NNN_pspgeo-vulkan), then the same spots in plain PSP mode (runs\NNN_psp-vulkan) to compare.
rem About 40 minutes. Needs Import PSP Files done once.
call "%~dp0autotest.bat" spots_pspgeo.txt vulkan pspgeo
call "%~dp0autotest.bat" spots_pspgeo.txt vulkan psp
