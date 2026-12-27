@echo off
rem port 11010 (12-20: "For all renderers really"): the automatic test run on every renderer, one after the
rem other: OPENGL, then VULKAN, then DIRECTX 9 (about 45 minutes each with the quick list). Each has its own runs\NNN
rem folder and reports. Optional: a spot list (default spots_quick.txt).
call "%~dp0autotest.bat" "%~1" opengl
call "%~dp0autotest.bat" "%~1" vulkan
call "%~dp0autotest.bat" "%~1" d3d9
