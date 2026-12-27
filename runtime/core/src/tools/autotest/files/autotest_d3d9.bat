@echo off
rem port 11010 (12-20: "Can you make a vulkan and dx9 bat?"): the automatic test run on DIRECTX 9. sho_pc.ini is
rem put back afterwards. Optional: a spot list (default spots_quick.txt). DIRECTX 9 / VULKAN runs are also compared
rem with the run marked good for OpenGL (autotest_mark_good.bat NNN).
call "%~dp0autotest.bat" "%~1" d3d9
