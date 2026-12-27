@echo off
rem port 11014 (12-20: "We also need a psp test preferably on vulkan", "add every renderer for it as well"): the
rem automatic test run in GRAPHICS MODE PSP on DIRECTX 9. sho_pc.ini is put back afterwards. Optional: a spot list
rem (default spots_quick.txt). Kept as runs\NNN_psp-d3d9, compared with good\psp-d3d9.
call "%~dp0autotest.bat" "%~1" d3d9 psp
