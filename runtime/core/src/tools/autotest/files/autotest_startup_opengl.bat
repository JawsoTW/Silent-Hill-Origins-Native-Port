@echo off
rem port 11029 (12-24: "just do startup checks for opengl and do full checks on dx9"): the START-UP check on
rem OPENGL only (spots_startup.txt: the start spot, a few minutes). Kept as runs\NNN_opengl like any OpenGL run. The full
rem DIRECTX 9 run is autotest_d3d9.bat (and autotest_retest_d3d9.bat for its flagged spots).
call "%~dp0autotest.bat" spots_startup.txt opengl
