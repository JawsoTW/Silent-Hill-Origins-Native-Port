AUTOMATIC TEST RUNS (ports 11000-11003, 12-19)

Start autotest.bat and walk away. Each spot: the game starts, New Game goes straight to the spot (LEVEL SELECT),
waits there, saves a picture and the log, quits. At the end the pictures are compared and the logs are scanned.

  autotest.bat                       quick list (spots_quick.txt), renderer from sho_pc.ini
  autotest.bat rooms_all.txt opengl  every room (213) on OpenGL
  autotest.bat spots_quick.txt gs    OpenGL against the PS2's own GS picture of the same frame (wrong looks)
  autotest.bat spots_quick.txt d3d9  DIRECTX 9 (also compared against the good OpenGL pictures)
  autotest.bat spots_menus.txt       rooms with the inventory, map and pause screens

  autotest_opengl.bat / autotest_vulkan.bat / autotest_d3d9.bat   the quick list on that renderer (port 11010)
  autotest_all.bat                   all three, one after the other (about 2 h 15 min)
  autotest_mark_good.bat NNN         make run NNN the reference for its renderer

Files:
  runs\NNN\compare.html   flagged spots side by side (reference / new / red where they differ)
  runs\NNN\compare.txt    every spot, worst first
  runs\NNN\scan.txt       per spot: freezes, slow seconds, shader builds in play, missing sounds, errors, NOT RUN
  log_patterns.txt        what the scan looks for (add lines, no rebuild)
  spot.txt / spot_menus.txt / spot_newgame.txt   the pad scripts (commands: wait, press, hold, stick, log, shot,
                          select, waitfocus, waitroom, include, repeat/end, exit)

Switches: PS2X_11000_OFF=1 (no rooms in LEVEL SELECT), PS2X_11001_OFF=1 (no shot / select / wait commands).

Port 11005: every run is in god mode (PS2X_GOD=1: Travis can't die) with port 11004's stale texture check on
(PS2X_11004_ON=1, OpenGL: a few drawn textures a frame are read back from the GPU and compared with the game's
current picture; a mismatch is logged once as "[tex] port 11004: STALE texture <name> in room <room>" and shows in
scan.txt as STALE). A list line can name its own script and the pictures it takes along the way:
  puzzle_elevator spot_elevator.txt panel ride1 ride2 ride3 ride4 arrived
spot_elevator.txt rides the hospital elevator and takes pictures while it changes floors (the floor numbers).
Script commands added: waitfocus * <time> (any menu item), skipifmenu <n> (skip the next n commands when a menu shows).
Port 11011: waitplay <time> waits until no cutscene or movie has played for 2 s; every spot script waits out its
room's cutscenes before the picture (up to 4 minutes; a spot may take up to 10 minutes).
Port 11014: PSP mode runs (GRAPHICS MODE PSP, as the launcher sets it; sho_pc.ini put back after):
  autotest_psp_vulkan.bat / autotest_psp_opengl.bat / autotest_psp_d3d9.bat   the quick list in PSP mode
  autotest_psp_all.bat               all three, VULKAN first
  autotest.bat spots_quick.txt vulkan psp   the same by hand
Folders runs\NNN_psp-<renderer>, references good\psp-<renderer> (autotest_mark_good.bat NNN knows). The PSP data file
is checked first (tools\psp_check.bat, as Play does). Needs Import PSP Files done once in the launcher.
Port 11017: waitfocus screen:<name start> <time> waits for a screen by its name, menu or not (the elevator panel
"hospital_lift_screen" is no menu); skipifmenu <n> screen:<name start> skips when that screen shows. The scan's FREEZE
and HITCH come from the log's window gaps in play (gaps right after the test's own picture or a window check are left out).
Port 11018: autotest_retest.bat [renderer] [psp] runs only the spots in spots_retest.txt (edit that list freely).
Port 11018: autotest_retest.bat [renderer] [psp] runs only the spots the last run of that renderer (PSP or not)
had something to look at (not hitches alone), plus spots_retest.txt (spots added by hand; edit freely). Each scan now
also writes retest.txt (its flagged spots). sho_autotest merge <out> <list>... joins lists, each spot once.
  autotest_retest_opengl/vulkan/d3d9.bat and autotest_retest_psp_opengl/vulkan/d3d9.bat: the same, each from its own renderer's last run.

Port 12600 (12-24: "Do them all", the bug-finding tools):
THE FRAME RECORDER. Every test run has it on (PS2X_12600_ON=1; needs debug\sho_debug.dll). It keeps the last 300
window frames: draws, triangles, clears, new textures and uploads, programs linked (and how long), disc reads, files
opened and sound cues asked for. It writes logs\rec12600_NN_<why>.txt on a frame over 100 ms (PS2X_12600_SLOW_MS),
at a script's "record [word]" step and at the end, with the last 3 frames' draws one by one. Each spot's files are
moved to <id>_rec12600_*.txt in the run's folder. Outside tests: sho_pc.ini recorder=1. PS2X_12600_OFF=1: never on.
FIX CHECKS (12601). After every run, sho_autotest fixcheck reads fix_checks.txt and writes fixcheck.txt: PASS, FAIL
(a confirmed fix looks broken again) or NOT RUN per check. Rules: ANY / ALL / NONE / MAX on log lines, SAME / DIFFER on
two pictures of a spot. fix_seed.txt (from confirmed_fixes.txt) lists the log line each confirmed fix wrote in this
run, to copy good ones into fix_checks.txt. autotest_fixes_opengl/vulkan/d3d9.bat runs spots_fixes.txt: the STATUS
box in a room (spot_status.txt) and after the elevator ride (spot_status_door.txt), and the room change's loading screen.
THE RENDERER SPLIT CHECK (12602). autotest_split.bat [d3d9|vulkan] [list] runs spots_split.txt on OpenGL and then on
the other renderer, then per spot in the second run's folder: <id>_split.png (left OpenGL, right the other) and
<id>_drawdiff.txt (the same frame's draws lined up: a draw one renderer left out or left less of, draws only one
made, lined-up draws with another state). The script step "drawcheck [suffix]" checks the next frame's draws one by
one (pixels each changed) into <id>[_suffix]_draws.txt. Every test run is capped at 30 fps (fps_limit=30 while it runs).
