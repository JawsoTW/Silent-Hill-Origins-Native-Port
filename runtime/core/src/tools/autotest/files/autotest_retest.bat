@echo off
rem port 11018 (12-20: "a bat for only testing the rooms you want to be tested", "pretty clever if it checks the
rem previous run file"): runs only the spots the LAST run of this renderer (and PSP or not) had something to look at
rem (its scan, read again with today's log_patterns.txt), plus the spots in autotest\spots_retest.txt (add by hand).
rem   autotest_retest.bat                  renderer from sho_pc.ini
rem   autotest_retest.bat vulkan           opengl, vulkan or d3d9
rem   autotest_retest.bat vulkan psp       in PSP mode (looks at the last runs\NNN_psp-vulkan)
rem Results as every run: autotest\runs\NNN_<renderer>\ (scan.txt, compare.html); the list used is in its list.txt.
call "%~dp0autotest.bat" retest %1 %2
