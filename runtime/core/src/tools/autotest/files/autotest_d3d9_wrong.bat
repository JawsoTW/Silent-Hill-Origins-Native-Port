@echo off
rem port 11030 (12-24: "at least for dx9 checking the area that are wrong"): DIRECTX 9 on the spots where it still
rem looks wrong (spots_dx9_wrong.txt). Kept as runs\NNN_d3d9, compared with good\d3d9 and good\opengl.
call "%~dp0autotest.bat" spots_dx9_wrong.txt d3d9
