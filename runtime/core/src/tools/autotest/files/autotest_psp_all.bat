@echo off
rem port 11014 (12-20): the PSP mode test run on every renderer, one after the other: VULKAN first (its shaders
rem build quickest), then OPENGL, then DIRECTX 9. Optional: a spot list (default spots_quick.txt).
call "%~dp0autotest.bat" "%~1" vulkan psp
call "%~dp0autotest.bat" "%~1" opengl psp
call "%~dp0autotest.bat" "%~1" d3d9 psp
