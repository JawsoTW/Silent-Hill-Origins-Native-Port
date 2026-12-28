# Changelog

Everything that has changed compared to the original PS2 game, and how the port got here. Grouped by area, newest work first inside each group.

This covers the code in this repository: **Beta 0.913** (28 December 2026: PSP props keep their poles with ADD PSP GEOMETRY), with Beta 0.913, Beta 0.912, Beta 0.911, Beta 0.91, Beta 0.901 and Beta 0.90 in their own sections below. Beta 0.88 (12 December 2026) was everything up to change 8146 plus the launcher updater (8800–8805), the save / load screen work (8609–8611, 9000–9010), FSR updates (8003–8006) and the film grain setting move (8007). Every item has an off switch for testing, and the full technical history of every change, with its number, is in [`docs/PATCH_HISTORY.md`](docs/PATCH_HISTORY.md). The numbers in brackets below point there.

---

## Beta 0.913 (28 December 2026): PSP props keep their poles

- **PSP props keep their poles:** with ADD PSP GEOMETRY on, signs, shelves and other extra PSP props no longer miss their poles, posts or legs (for example the floating stop sign by the post office). The PSP data file is rebuilt once by itself the next time you press Play. [15110]
- Version number Beta 0.913. [8814]

## Beta 0.912 (28 December 2026): graphics presets

- **Graphics presets:** the HANDHELD, BALANCED and HIGH presets are gone for now. GRAPHICS MODE is PS2, PSP or RECOMMENDED again, in PC Settings and the launcher. RECOMMENDED is the old mix of PS2 and PSP settings (PSP GEOMETRY stays off) and turns on none of the newer graphics options, and new installs start in RECOMMENDED. [15051]
- **Graphics mode turns the extras off:** choosing PS2, PSP or RECOMMENDED now also turns the extra graphics effects off (ambient occlusion, reflections, colour grading, texture filtering, clarity, texture quality, surface detail, model rounding, the fog options, weather, cutscene depth of field, field of view), so you get that version's look. The Game tab and the display settings (resolution, anti-aliasing, upscaling, HDR, frame rate limit) are left as they are. [15052]
- Version number Beta 0.912. [8813]

## Beta 0.911 (28 December 2026): menu words, window title and Linux icons

- **Main menu words on OpenGL:** the main menu words no longer show up black on the OpenGL renderer. [7702]
- **Window title:** the game window's title bar now says Silent Hill Origins instead of PS2-Recomp. [14800]
- **Linux icons:** on Linux the game and launcher windows show the game's icons (taken from your disc the first time the launcher starts) instead of a blank square, also with Vulkan, and the AppImage has a proper icon. [14900]
- **Fewer source files:** the decompiled code is grouped about 75 functions per file, each under its address and name, so the repository has about 1,600 files instead of almost 12,000. The code itself is the same (`tools/merge_decomp.py`, `decomp/MERGED_FILES.md`).
- Version number Beta 0.911. [8812]

## Beta 0.91 (27 December 2026): the big update

Beta 0.91 brings in everything made since Beta 0.901 that has been checked: hundreds of fixes, speed work, new graphics options, new game modes, mods, a randomizer and rearranged menus. Two things are not in this release yet: ray traced / outdoor sun shadows and the Retro Travis model. Most new options are off by default and can be turned on in PC Settings or the launcher.

### Bug fixes

- **Characters no longer go invisible on DirectX 9:** Travis and others could vanish in some rooms and boss fights. [10544]
- **Shiny monsters stay solid:** bosses and monsters with shiny skin no longer turn see-through for a moment when the camera passes close. [10547]
- **Right room after Level Select:** the game always knows which room it's in, even when a new room takes the old room's place in memory, so room-based effects use the right room. [14000]
- **Floating objects and pickups set down:** under Bug Fixes, objects and pickups the original game leaves hanging in the air (an ampoule over a barrel, trash cans, newspapers, boxes) are set down onto what is under them. Moved pickups move in the game too, so flashlight shadows and the inventory keep the new place. Barbed wire and other things hung over fences stay where they belong, Travis's weapon stays in his hand, and lowered props cast their flashlight shadow from where they really are. [15019, 15020, 15024, 15026, 15027, 15030, 15031, 15038, 15040, 15045, 15046]
- **No more blinking at camera cuts:** characters no longer blink or jump for a moment at camera cuts in cutscenes and during boss fights. [11500]
- **STATUS picture:** the inventory's STATUS picture no longer shows the item you just picked up, goes missing, or turns into an item picture after loading with the inventory open. Door fades always start from what was on screen. [9200, 11501, 11503]
- **Video memory no longer fills up** slowly during long play on Vulkan, OpenGL and DirectX 9. [11502]
- **Vibration stays off:** saving PC Settings no longer resets other settings. [13800]
- **Door loading picture** is never an old room. [14100]
- **No static in the elevator:** the screen no longer turns into flat static during the elevator ride (seen with the PSP Travis model). [11608]
- **PSP textures stay PSP:** in PSP mode, PSP textures no longer turn back into PS2 ones when another part of the room loads. [11601]
- **PSP GEOMETRY props:** no floating cabinet piece, props take the level's light instead of being too bright, the hallway newspaper and elevator panel are drawn whole and no longer show through walls. [9800, 9801, 9802, 9803]
- **Rubble yard:** the black patch and see-through crack by the fence in the town are filled in. [14700]
- **Room 205 door handle** no longer turns very white in the flashlight. [9611]
- **Staff lounge note** catches the flashlight (original game bug, under Bug Fixes). [10802]
- **Sounds finish properly:** the sound timer runs as on a PS2, so sounds waiting for a free channel still finish or loop, and looping room sounds (like the air conditioner hum) come back. [9505, 9508]
- **Monsters no longer pop in** out of the fog in the town. [12000]
- **Dark Streets in PSP mode:** starting it from Level Select no longer freezes on a black screen; the game is no longer held to the PS2's memory size. [11401, 11405, 12100]
- **Anti-aliasing on 3D only:** FXAA and SMAA no longer blur menus, text and the HUD. [12308]
- **DirectX 9:** fixed crashes going to the pause or main menu, missing indoor shadows, Travis missing with very dark textures, hangs and very slow first start. [10516, 10517, 10519, 10520, 10521, 10522, 10524, 10526, 10527, 10530, 10534, 10542]
- **OpenGL:** fixed a graphics card hang as the 3D comes up and the "low quality that doesn't change" picture. [10515, 10533]
- **Window shape:** the picture always takes the window's own shape, even odd ones like 116:57. [10700, 10701]
- **Models are no longer converted again at every start.** [9320, 13500]
- **Linux AppImage:** carries the new letters and buttons, uses only this build's files, and is much smaller (no cache files). [6508, 6510, 11101]
- **Linux launcher:** Import PSP Files works, and Play always starts the Linux game. [11100, 11102]
- **Linux sound** goes through PulseAudio / PipeWire (no more choppy sound). [6509]
- **Main menu words:** OPTIONS and EXIT GAME show in every language, put together from the letters of your disc's own menu words, and the E at the end of EXIT GAME is no longer cut off. [7701]

### New graphics options

- **Weather:** falling ash and rain on the outdoor streets, with splashes; every drop makes its own splash and ash melts where it lands. The rain turns blood red as your kill count goes up (RAIN COLOUR BUTCHER after beating the game). [11700, 11710, 11790, 11791, 11796, 11797, 12311, 12312, 12314, 12315, 13402, 13404, 13405, 13407, 13408, 13409, 13410, 14001, 14200, 14600, 14601, 14602]
- **Colour grading** (OFF / ENHANCED). [11730, 14404]
- **HDR output** for HDR screens (Vulkan). [11792]
- **Fog:** new distance fog looks (Smooth, Deep, Modern), ground fog, soft glows around lights, a soft fog edge outdoors, and a Fog Amount setting for weaker PCs. [12303, 12304, 12309, 12316, 14405, 15001]
- **Ambient occlusion** (GTAO Half / Full), stronger and easier to see. [12300, 12302]
- **Reflections** on shiny floors, metal, windows and cars. [11720, 11798, 11799]
- **Texture filtering, surface detail and model rounding** (smoother character edges). [11740, 11770, 11780]
- **Clarity** slider: brings out detail on the 3D world only. [11750, 12306, 12307, 13412, 13413]
- **Cutscene depth of field** that keeps the characters in focus, and a **field of view** setting. [11793, 11794, 12313]
- **Sharper map:** no lines between map pieces, map words in a sharp font, HD FONTS back as one switch. [11900, 11901, 11902]
- **Presets and overlay:** one PRESET setting (PS2, PSP, HANDHELD, BALANCED, HIGH) and an optional frame rate counter with a frame time graph. [12503, 14403]
- **Render distance removed:** the game always uses its own view distance outdoors. [15000]
- **ADD PSP GEOMETRY** is now an ON / OFF switch. [15002]

### New game modes and extras

- **New Game difficulty:** NORMAL, HARD and EXTREME 1 to 10, each tougher than the last, with fewer healing items on HARD and EXTREME. [13101, 13113, 13114, 13115, 13117, 13118, 14504, 14505]
- **New Game Plus:** start again from a cleared save with your weapons, ammo, health items and outfits. [13100]
- **Boss Rush** (all six bosses in a row, timed) and **Survival** (hold out on the streets as more monsters come). [13102, 13103, 13106, 13107, 13110]
- **Music player** and **model viewer** on the Extras page. [13104, 13116]
- **Unlockables** kept in one system save shared by all your saves; Extras and Accolades unlock after you finish the game. [13105, 13111, 13112, 13119]
- **Randomizer** tab in the launcher: shuffle items, weapons, monsters, keys and even where doors lead, with a shareable seed code. [13700, 13701, 13702, 13703, 13704]
- **Mods:** drop a mod's folder into the mods folder; mods can replace whole disc files or single models, textures, sounds and text, and the launcher has a Mods tab. [13300, 13301, 13302, 13303, 13304]
- **Save backups:** keeps the last 3, 5 or 10 copies of each save. [12500]

### Sound, menus and controls

- **Sound page:** separate music, effects and cutscene volume sliders (0 to 100%), and an option to mute when the game isn't in focus. [12501, 14300, 14400, 14402, 14506, 14508]
- **Subtitles:** bigger subtitles, a dark box behind them, and colour-blind friendly colours. [12502]
- **Options, Controls and PC Settings rearranged:** volume sliders first on Options, SUBTITLES and MAP ZOOM on PC Settings > Game, VIBRATION on Controls, new Controls pages, Game and Extras in one tab, the PSP tab's options moved onto the other pages, help text for the highlighted choice, and holding left or right keeps changing a setting. [11795, 12505, 13108, 13109, 13400, 13401, 14401, 14500, 14501, 14502, 14503, 14507, 14509, 14510, 14511, 14512, 14513, 14599, 11300]
- **PSP settings switch while playing**, without a restart. [12700]
- **New Steam Controller works without Steam** (SDL 3.4). [11200]
- **Separate switches** for PSP monster and character animations. [11607]
- **Save screen button prompts** can be placed with sho_pc.ini. [13000]

### Speed

- **Faster start-up:** the game keeps waiting for its start-up shaders instead of giving up, and shaders and the flashlight code build much faster. [9309, 9310, 9322, 9323, 9324, 9325, 12404, 12407]
- **Lighter to run:** the sound thread no longer uses most of a CPU core, the burning house and mirror rooms cost less, more draws are joined, Vulkan no longer waits each picture, and the intro road fog uses fewer layers. [10103, 10104, 10105, 10106, 10107, 10108, 10109, 10110, 10111, 10112, 10508, 10529, 10535, 10803, 10807, 12202]
- **Less memory work:** the game asks the PC for far less memory while it runs, the last PS2-only memory pieces are gone and the collision maths is plain C, with the same results. [8706, 12402-12434, 12436]
- **Shared renderer base:** OpenGL, DirectX 9 and Vulkan now all draw through the same base, so a fix in one place fixes every renderer. OpenGL uses OpenGL 4.6 with its faster 4.5 upload calls. [10510, 10512, 10513, 10514, 13900, 13901, 13902]

### Tools

- **Windows build on Linux:** `build_windows.sh` builds sho.exe, launcher.exe and psp_tool.exe on Linux with the same compiler build.bat uses, and makes the release zip. No Wine needed.
- Test and log tools (autotest, PSP file check, in-game debugger, profiler) are in the source and off in normal play. [11000-11030, 11600-11606, 12600-12612, 12800-12808, 12900-12905]
- Version number Beta 0.91. [8811]

## Beta 0.901 (20 December 2026)

- **Each platform updates from its own file:** the launcher's Update now only takes this platform's release file: Windows `SHO_Native_Port_Windows.zip`, Linux AppImage `SHO_Native_Port_Linux.AppImage`, Linux game folder `SHO_Native_Port_Linux.tar.xz`. On Linux, Update now installs the new version instead of only opening the release page; settings, saves and PSP files are never overwritten and the old files are kept. A file name with the version in it also works (`SHO_Native_Port_Windows_Beta_0.901.zip`). [8806, 8809]
- **Version letters count:** a version like 0.90a is now newer than 0.90. [8809]
- **Linux build fills the game folder:** `build.sh` now puts the launcher, the debug tools and the game's fonts and other files into `build/pc` on a fresh build, not only `sho` (as `build.bat` does on Windows). [6507]
- Version number Beta 0.901. [8810]

## Beta 0.90 (20 December 2026)

- **PC Settings split into Video and Graphics pages:** the old "Display & Graphics" page is now two pages, Video and Graphics, in the game's PC Settings and in the launcher. [9100]
- **Saving is fully native:** the PS2 memory card drivers no longer load and the old card image is never opened. Saves stay as `N.sav` files, and old saves load as before. [9400]
- **Sound is fully native:** the PS2 sound modules no longer run on the emulated sound/IO processor. Sound effects, reverb, music streaming and cutscene sound are played by new plain-C code straight through SDL3. The old path is still there with `sound=iop` in `sho_pc.ini`. [9500, 9501]
- **3D goes straight to the PC renderer:** the game's 3D models, level, effects and shadows no longer build PlayStation 2 graphics-chip lists that nothing used; the PC renderer already draws all of it from the game's own calls. Less work every frame, and the picture is unchanged. [9600]
- **Textures found faster:** each model keeps a direct link to its texture instead of looking it up by name every frame. [9601]
- **Menus with the PS2 graphics-chip front end off:** in the test mode that turns the emulated graphics chip's front end off (`PS2X_5527_ON=1`), menu words and pictures now show; the game's 2D is always matched to its own frame. No change in normal play. [9604]
- **Coloured menu text keeps its colour:** dark coloured words in menus (for example the inventory's unlit red Reload) no longer turn black or vanish on dark backgrounds; they keep the game's own colour. [9201, 9205]
- **Coloured words match the text around them:** same font, weight and size as the rest of the page. [9206]
- **Menu highlight colour changes at once** when you scroll, instead of fading over a third of a second. [9207]
- **Save / load screen text is bold and black**, matching the weight of the red current line. [9208]
- **PSP GEOMETRY props lit right in torch-lit rooms:** the PSP's extra props (plants, window panes, bottles and the like) no longer leave a black area in a torch room, are no longer washed out white, and clear parts of leaves no longer show square outlines. [9202, 9603, 9606]
- **The emulated PS2 graphics chip's front end is off by default:** the game's graphics packets are no longer turned into GS drawing work that nothing showed; only what the game reads back (signals, texture uploads, readbacks) still runs. Less work every frame. The old way is still there with `PS2X_5527_OFF=1`. [9605]
- **Moved pieces keep the room's lighting:** a piece the game moves after the room is lit (the heart cooler's lid in hospital room 204) no longer pops to a different light or turns orange, and the flashlight shines on it. [9607, 9609]
- **Less emulated graphics-chip work:** texture uploads no longer get copied into the emulated GS memory that nothing reads any more [9608], and the game's graphics transfers finish within its own turn instead of a round trip through the emulated interrupt [9610]. Off switches `PS2X_9608_OFF=1` and `PS2X_9610_OFF=1`.
- **No freeze when pausing or skipping a cutscene:** the native sound code and the sound chip no longer wait on each other (the Lisa cutscene in the sanitarium froze when skipped). [9502]
- **The game's vblank work finishes in its own turn:** with the GS front end off, the vblank's graphics chain no longer waits on the emulated interrupt; doors and fades keep their timing. [9612]
- **PSP GEOMETRY rooms no longer go black:** rooms whose level mixes vertex layouts (the butcher shop back room, the staff lounge) now draw mesh by mesh, and a mesh that shares its material with another layout gets its own copy; the model cache is rebuilt once for this. [9614, 9615, 9616, 9618]
- **RECOMMENDED graphics preset leaves PSP GEOMETRY off.** [9613]
- **Drawing list made smaller and the window stops waiting on the game:** each model's face weights and material colours sit in the frame's own lists instead of full size in every record [9620]; the window copies each game frame once and makes its pictures without holding the game's draw lock (off switch `PS2X_9621_OFF=1`) [9621]; and with the GS front end off, the game's GS-to-GS picture copies that nothing reads are skipped (off switch `PS2X_9622_OFF=1`) [9622].
- **Room 205's door handle looks like room 206's (PS2 BUG FIXES):** in the original PS2 level the hospital hallway's room 205 handle kept a desk texture, so it glowed white under the flashlight; it now takes the door texture and mapping of the 206 handle, and the sides of both handle plates get their texture too. Off switches `PS2X_9617_OFF=1` and `PS2X_9623_OFF=1`. [9617, 9619, 9623]
- **Much less memory used:** the game's PS2 memory (main RAM, sound RAM, GS memory) now comes straight from the system instead of being filled up front, so only what the game really uses takes RAM; searches no longer touch never-used memory; code pages, idle GS memory and freed heap pages are handed back to the system (main RAM ~32 MB -> ~17 MB in play, sound RAM 2 MB -> 0, GS memory 4 MB -> 0 with the GS front end off). The game's memory now sits in one native memory window ready for the C rewrite. Off switches `PS2X_9700_OFF=1`, `PS2X_9704_OFF=1`, `PS2X_9705_OFF=1`, `PS2X_9706_OFF=1`, `PS2X_9708_OFF=1`, `PS2X_9711_OFF=1`. [9700, 9702-9712]
- **Torch rooms need less GPU work:** the torch's light picture draws its depth first, so the torch is worked out once per pixel and hidden pixels (like the mirrored room behind the mirror) are skipped. Same picture as before. Off switch `PS2X_9990_OFF=1`. [9990]
- **The intro road has fog like the town streets:** the disc gives the opening road's drifting mist far fewer, fainter sheets in a near-black colour, so only the background fog showed. On the intro road the mist now uses the town's numbers and a light grey colour; the background fog and the town are unchanged. Off switch `PS2X_10300_OFF=1`. [10300]
- **Launcher no longer stutters while it checks for updates:** the check runs in a separate windowless copy of the launcher. The old way is still there with `PS2X_10400_OFF=1`. [10400]
- **Controllers work in the launcher again:** gamepad navigation in the launcher had stopped responding, because an earlier timing fix [7607] turned off SDL's automatic controller updates; the launcher now updates its controllers itself. [10600]
- **The launcher's controller buttons line shows again:** it now has its own line under the help line and is always shown, instead of only when nothing was highlighted. [10601]
- **ROG Ally touch screen works in the launcher:** taps on the screen now act as mouse clicks. [10602]
- **Native Vulkan renderer:** RENDERER VULKAN now draws through its own native Vulkan path instead of an OpenGL translation, and looks the same as OpenGL: textures, shader programs and draw state fixed, depth size, pipelines made ahead and fewer of them, no half-screen flip on AMD (ROG Ally), and the STATUS screen and loading show the game picture. It is the default for RENDERER VULKAN; `vulkan_native=0` in sho_pc.ini goes back to the older way. [9999, 9999b-9999e, 9999g-9999n, 10500-10507]
- **Flashlight dot on Travis's chest stays with him:** with smooth in-between frames on, the glow at the torch no longer runs ahead of Travis while walking; the 3D pieces drawn at the torch now follow the drawn torch. [10221]
- **Flashlight glow stays pinned to Travis:** while running with smooth in-between frames, the glow around the torch no longer drifts; camera, body, torch and glow now use one in-between moment per picture. [10223, 10224]
- **Radio static, heartbeat and fading sounds are back:** native sound now keeps following the game's volume while a sound plays (RWA's volume slide in plain C), so the radio's static and the heartbeat play again, 3D sounds get louder and quieter with distance, and fade-outs work. Off switch `PS2X_9506_OFF=1`. [9506]
- **Shaders build on the game's first loading screen:** the game now waits for its shaders on its own first loading screen (the red stained wall) instead of a separate screen, the progress shows over the game's screens, and the save-check screen is no longer skipped. [9312-9318]
- **Shaders no longer rebuilt in play after short runs:** the game kept forgetting shaders it hadn't used in its last few starts, so rooms built them again while playing (small hitches). Now every shader of the renderer you use is kept and built at start. [9319]
- **No more seams in the burning house floor (PS2 BUG FIXES):** the breakable floor's pieces are fitted into the level's hole and welded as one piece, and the last seam where they meet the door threshold is closed; the floor still breaks in the cutscene. Off switches `PS2X_10808_OFF=1` and `PS2X_10809_OFF=1`. [10801, 10808, 10809]
- **Shaders are built before play, with a "getting the graphics ready" screen:** no more lag and blinks the first time outside (worst on the ROG Ally). The list holds only what the chosen renderer uses, and the screen shows from boot, so on the Ally's OpenGL the wait went from about 110 s to about 12 s. The launcher no longer builds the game's shaders or shows that screen. [9300, 9303-9308]
- **Game heap and malloc native:** the game's heap now lives in the native memory window, and its malloc / free / realloc family runs as plain C; F9 captures and the debug tools still see it. [9713, 9714, 9715]
- **Disc reading fully native:** the game's file reads no longer go through the emulated IOP's RTF / streaming modules; they are answered on the PC straight from the disc image. [9850]
- **Faster calls between game functions:** one list of the functions the PC watches, and every other call between hand-written game functions takes a fast lane (small functions run straight away); the first game functions (string and memory helpers) are now plain C. [9900-9903]
- **Fewer draw calls:** still props and posed characters are joined into far fewer draws, using texture arrays (an atlas on DirectX 9), within one VRAM budget. Same picture. [9950-9953]
- **Job system:** posing characters, moved and morphed models, and the in-between pictures are worked out on worker threads, each with its own memory arena, instead of all on the window thread. [9970-9973]
- **CPU time log by thread and part** (log only). [9980]
- **Japanese switches without a restart:** PC SETTINGS > LANGUAGE switches to and from Japanese while the game runs, with HD letters, PC Settings text and the main menu words right. [10000-10003]
- **Fire, effects and 2D drawn in fewer draws:** fire / smoke / spark draws join into runs with their own UVs, colour and matrix; neighbouring 2D draws and effects with the same state are drawn as one run; neighbouring still props are joined. Same picture. [8147-8150, 8161, 8164, 8166]
- **Solid surfaces depth-tested before the lit shader runs**, with that program built at boot (no freeze in the on-fire cutscene). [8151, 8152, 8154]
- **A long window stall no longer skips part of a cutscene.** [8153]
- **No more CPU wait for the black-picture check:** its twice-a-second GPU read-back is off by default. [8901]
- **Arena memory in plain C:** arenas and pools, with the 3D draw's per-frame lists in a frame arena. [8700-8702]
- **OpenGL state kept by the game instead of asked of the driver** (about 25 questions fewer per draw); the launcher doesn't use it, so it stays quick. [9602, 9624]
- **Mirror rooms faster:** the pixel check near mirrors no longer makes the window wait for the GPU. [9203, 10100]
- Also included, as logs only or switched off by default: 8155, 8156, 8157-8160, 8162, 8163, 8165, 8167, 8900, 8902-8906 (half-size fog test and the FOG RESOLUTION option, added then removed), 9999d, 9999g, 9999h, 9999n, 10501 (Vulkan test window pictures: off unless `vulkanpicturetest=1` in sho_pc.ini [10518]), 10502, 10505, 10506.

## Beta 0.88 (12 December 2026)

- **Name, copy and delete saves.** On a save in the save / load list, Square (X on an Xbox pad, Tab on the keyboard) opens a small menu: Name this save, Copy this save, Delete this save. Keyboard shortcuts: F2 name, Insert copy, Delete delete. [9000]
  - **Name:** up to 20 letters, typed on the keyboard or picked letter by letter with a controller. A named save shows its name in the list; an empty name goes back to the game's own text. The name is kept in a small `N.name` file beside `N.sav`, never inside the save.
  - **Copy:** makes a new save with the next free number, shown just above the original.
  - **Delete:** asks first (with "No, keep it" picked), and never really erases: the save moves to `saves\deleted\` with the date and time in its name.
- **Button prompts on the save screen:** the hint line and the name / copy / delete menus show the right button pictures for your controller, or the bound keyboard keys. [9001, 9004]
- **Save screen looks like the inventory:** over gameplay, the sides outside the menu box are plain black, fading in and out steadily like the inventory's. [9002–9004, 9006, 9007]
- **Clearer hint line:** always shown, kept inside the frame on the bottom line, and drawn fully solid. The name / copy / delete menu text and icons are fully solid too, no longer see-through. [9003, 9005–9010]
- **Save list scrolling fixed:** the list moves only with the mouse wheel or a held arrow (no more runaway scrolling), and the arrows are bigger and easier to click. [8609]
- **Mouse lines up on the save screen:** clicks land on the right line with the menu's 16:9 box at any window shape. [8610, 8611]
- **Film grain setting moved:** the grain toggle is now in PC Settings (and in the launcher) instead of Extra Options. [8007]
- **FSR ULTRA QUALITY:** a new, sharpest FSR upscaling choice. [8005]
- **FSR is a little cheaper:** one full-screen pass fewer, and pictures FSR no longer uses are freed. Your FSR setting always stays as you set it. [8004, 8006]
- **Size readout:** with the FPS counter on (Insert), the top right shows the 3D picture size, the shown size and the FSR mode. [8003]

## Beta 0.87 (12 December 2026)

- **The launcher keeps the game up to date.** When it opens, it checks this repository's GitHub releases in the background. If a newer one is out, **Update now** at the top right downloads it, checks it, swaps the files in and restarts. Your saves, settings and PSP files are never touched, and the replaced files are kept in `updates\old-...` in case you want them back. "What's new" opens the release page. Turn it off with CHECK FOR UPDATES on the Game tab. [8801, 8804]
- **Version number** shown in the launcher (next to PC SETTINGS) and in the bottom-right corner of the main menu. [8800, 8802]
- **"Update available" on the main menu:** when the launcher has seen a newer release, the main menu says so. The game itself never goes online. [8802]
- Test-only switches for trying the updater without a real release (`update.ini`: `test_source=`, `test_version=`). They do nothing unless set. [8803, 8805]

## Latest (December 2026)

- **Keyboard and mouse in every menu:** Space picks, Backspace goes back, Esc / right click closes; the mouse works in the inventory (tabs, item wheel, item menu), the map (wheel zoom, edge pan, notes), yes/no boxes and the pause screen, and a stray click on pause no longer quits. Prompts show Enter / Escape key icons. [8601–8608]
- **SMAA and FSR sharpness:** SMAA added to ANTI-ALIASING, and a new FSR SHARPNESS setting (Off to Max). [8002]
- **Less memory:** no depth buffers on copy-only pictures, old anti-aliasing pictures freed when you change the setting, colour palettes applied without a full-screen overlay, smaller PC Settings backdrop, the old memory card image read in pieces, 2D pictures let go at loading screens. [8200–8205]
- **PSP mode fixes:** burning house floor and stair railing colours, barbed wire no longer striped, a black-intro check. [8300–8306]
- **Faster with monsters around:** shadow pictures pooled and redrawn only when needed, fewer copies of posed models, posing on the GPU for Vulkan too, models prepared ahead. [8105–8116]
- **Faster burning house:** see-through fire and smoke draws joined into fewer draws, and the torch shadow drawn only where it counts. [8135–8139]
- **More of the PS2 replaced with native parts:** the graphics "done" signal, the screen refresh timer and the sound/IO processor (now on its own thread) work natively instead of being emulated, so sound keeps running smoothly even when the game is busy. [8117–8121, 8124–8126]
- **Freeze fixes:** no freeze after the burning-house floor cutscene, and finished functions are never run twice (an inventory freeze). [8128, 8132, 8133]
- **Burning house cutscene no longer freezes** when it plays to the end (Alessa pickup). The outdoor hitch fix now stays out of in-game cutscenes and the door wipe. [8134, 8146]
- **Outdoors as smooth and fast as indoors.** Less work per frame for the level, and parts of the level the camera can't see are skipped. [8102–8104]
- **Character posing on the graphics card** (OpenGL): monsters and Travis are posed by the GPU instead of the CPU. [8111]
- **No more outdoor blinks** from the screen refresh timer firing in the middle of a frame. [8127]
- **Inventory fixes:** no freeze when opening it, no black blink when a new item comes into view or on L1/R1, and the STATUS picture no longer turns into an item icon after Options. [8129–8131, 7320]
- **Screen shape:** the picture keeps one steady shape between menus and gameplay; plain black outside the picture (the red border is gone); at 4:3 the menus use the game's own 4:3 layout and letter widths, while our main menu stays as it is. [7309–7320]

## Earlier in December 2026

- **Frame pacing option (PS2 / PSP).** PS2 is the default: the game runs at its original 30 frames a second, and the PC draws smooth in-between frames, so it looks like 60 or more without changing how the game plays. PSP runs the game at 60, the way the PSP version did (Travis turns faster there). [7655–7662, 8100, 8101]
- **New fonts.** The game's letters are replaced by our own look-alike fonts under an open licence (Spectral for European languages, M PLUS 1p for Japanese), drawn fresh into the game's own letter boxes. Small dark text on the paper menus uses a heavier weight so it stays readable. [7950–7957]
- **Japanese.** Japanese is now a game language, using the Japanese text and letters already on the US disc. There is also a Japanese confirm/cancel toggle (Circle confirms, Cross cancels), separate from the language. [7930–7932]
- **Controls page in the game.** Options > Controls is now a rebinding page on the game's own background: a hand-drawn controller with what each button does, and keyboard keys under each one. Changes are saved straight away. [7940–7948]
- **Button icons follow the controller you use.** New AUTO setting (the default): PlayStation icons for PlayStation pads, Xbox icons for everything else, and keyboard key icons as soon as you use the keyboard or mouse. Key icons match your keyboard layout (including AZERTY, QWERTZ, Japanese JIS and ISO keys) and the game's language. [7910–7914]
- **Anti-aliasing and upscaling.** New settings under Resolution: ANTI-ALIASING (Off, FXAA, SSAA 1.5x, SSAA 2x) and UPSCALING (Off, FSR Quality, Balanced, Performance). Work on all renderers. Off by default. [8000, 8001]
- **Save messages reworded for PC.** The memory card messages now talk about save data and the saves folder, with short "Checking Save Data" / "Saving Data" lines and a "do not close the game" note. [7900–7902]
- **PSP import from the build folder.** Everything Import PSP Files needs now lives in `build\pc\tools`, and the file picker no longer uses PowerShell. [7920]
- **Easier-to-read PC Settings.** Text gets a thin solid outline so it stays readable on the dark stained pages; greyed-out options are clearly grey and can't be picked, but still show their help on mouse-over. [7800–7805]
- **Render distance.** New setting NORMAL / X2 / X3 / ZONE: outdoor streets draw farther, with the fog moved out to match. Less pop-in. [6700]
- **Launcher always copied.** The build now copies `launcher.exe` and the PSP tool every time, so a fresh build folder always has them. [7700]

## Timing, smoothness and loading

- Fixed the outdoor hitches: a late shadow picture upload made some frames wait an extra screen refresh. [7654]
- Fixed the slow and sometimes ignored pause: both thumb sticks were flooding the menu with "pushed" events while walking. [7647]
- Door and area changes: no black blink, no stuck picture, and the fade starts from the right frame. [6900–6908, 7603, 7604, 7620–7626]
- Outdoor streets no longer show a frame from before or blink while the next area streams in; the window waits for a complete frame instead of showing a mixed one. [7605, 7614–7616]
- Character models are converted once, before play, and kept in a cache on disk, so nothing converts during gameplay. [7606, 7617]
- All shaders are built at start-up, before the save check, so there are no shader hitches in play. [7608]
- Frame limiter sleeps instead of spinning the CPU, shows each game frame evenly, and never goes over the FPS limit. [7600, 7609–7611]
- Room fog no longer drops out for a moment outdoors. [7612]
- The window never waits for a load to finish before drawing. [7602]
- Controllers are read on one thread only, which removed input hiccups. [7607]
- Sounds keep playing at full length when the game is busy for a moment. [7003, 7210–7213]

## Screen shape and menus

- Menus keep their own shape and are drawn as large as the window allows; gameplay always fills the whole window or screen, whatever the resolution. [7300, 7305, 7306]
- 4:3 switches live (no restart); our main menu moves its items and logo to their 4:3 places, and the other menus follow the game's own 4:3 layout. [7301–7304, 7316, 7317]
- Inventory STATUS picture shows again at any window size. [7307, 7308]
- Fullscreen choice: Off (window), Borderless (covers the taskbar) or Exclusive. [6602, 6615, 6616]

## Renderers and graphics card

- **Renderer choice:** OpenGL, Vulkan and DirectX 9, in the launcher and in PC Settings. OpenGL is the most tested; the others are experimental. DirectX 12 was dropped: it had no advantage over Vulkan, and a saved DirectX 12 choice now uses Vulkan. [6610–6660, 8500]
- First step of a fully native Vulkan renderer: menus, loading screens and PC Settings can draw through our own Vulkan code, with a pipeline cache on disk. [8501]
- **Graphics card choice** by name, and the game picks the fast card by default on laptops with two. [6600, 6661]
- The window, input and drawing run on SDL3 and our own code (the earlier raylib layer is gone). [6601, 6610–6616]
- Vulkan uses more than one CPU thread and builds its pipelines ahead. [6623–6626]
- Faster drawing: levels and still models stay on the graphics card, fewer stalls, faster maths. [6000–6009]
- Faster start-up: shaders compile in the background and are cached. [5300, 5301]

## Memory use

- Big cuts in graphics and system memory: palette textures stay small on the graphics card, no duplicate texture uploads, textures streamed per room, smaller render targets, no leftover copies of models and level data. [5600–5613]
- Music streams instead of being kept fully decoded; smaller sound and PSP file buffers. [5700–5706]
- Smaller disc reading and sound-processor buffers. [5800–5805]
- Unused caches are freed at room loading screens; fewer small allocations; leaks fixed. [5900–5919]
- The FPS counter (Insert) shows graphics memory too. [5302, 5611]

## The game runs natively

- **No emulator, no recompiler.** All game code (8,852 functions) and all sound/IO processor code (1,122 functions) runs as hand-written C/C++. The recompiler the port started from is no longer used or downloaded. [4800–4899, 5500–5564]
- The PS2's graphics chip is no longer emulated for drawing: the game's own draw calls go straight to the PC renderer, 3D and 2D. [4415, 4830–4896, 5400–5411]
- Movies are decoded on the PC, with a native movie player; no stutter on the Konami logo. [4801, 4822, 4823, 4825]
- Sound runs through SDL3 with the PS2 sound chip's own smoothing, reverb, clipping and envelopes, matching the real hardware. [5200–5207]
- Game files are read from the ISO by PC code; no emulated disc drive for files. [3101, 3103]
- Game timers run off a clock the port keeps itself, not the operating system's. [4840, 4841]
- Game maths (float rounding and compares) behave exactly like the PS2's processor. [4700, 4701, 6002]
- Start-up crash fixed (about 1 in 4 starts). [5560, 5564]

## Original game bug fixes

These are under the **Bug Fixes** toggle, so you can turn them off for the untouched PS2 behaviour.

- Reloading a gun no longer moves the cursor to another gun or changes how it looks. [7202]
- Items lying in dark torch-lit rooms (e.g. the sanitarium otherworld laundry) are no longer lit up. [7203, 7209]
- The staff lounge note is lit only by the flashlight beam. [7204, 7215]
- No ground shadow under a dead body. [4901 → 5100, 5101]
- Menu cursor sounds keep working after quitting to the main menu. [5102, 5104]
- Floating pickups put back on the ground. [4405]
- Walls with broken lighting smoothed (sanitarium stairway). [2500]

## Port bug fixes (things the port itself had wrong)

- Items in sinks and on cars stay where the game puts them; all items checked against their original places. [7000, 7002]
- No black triangle on some items when picking them up. [7001]
- Button presses no longer stick when pausing or picking up. [7004]
- Button prompts for quick-time "tap" moments match your controller. [7200, 7211]
- A big inventory stays smooth, and item pictures no longer go missing or repeat. [7201]
- Map screen: steady when zooming, no wrong or black maps, no white flash entering the hospital. [6800–6805]
- Accolades show the right picture; Travis's shadow stays under him. [6300, 6301]
- Cooler lid in hospital room 204 lit like the rest of the room; soft model edges blended like the PS2. [7500, 7501]
- Fog streak across the screen fixed; close-up pictures (memos, doors, drawings) no longer go black. [5521, 5523, 5525, 5526]
- Inventory item photos no longer black. [5617]
- Many drawing fixes from checking the PC drawing against the game's own code: flashlight, shadows, light picture, glass, blood pools, signs, flares. [2100–2171, 4400–4442, 4500, 4501]
- Sidewalks and ledges you could fall through fixed (the PS2's small vector programs now run to their end). [4600]

## Controls and input

- Full keyboard and mouse in every menu, including inventory, map, elevator and puzzles. [4201, 4300, 4301]
- Mouse pointer hides while you play and comes back when you move it; panel pointer matches the menu pointer size. [7207, 7208]
- Rebindable controls for keyboard, mouse and controller, in the launcher's Controls tab and now in the game. [3106, 3107, 4200, 7940]
- Controllers on Linux and Steam through SDL3. [6503]
- Controller vibration. [2300]
- Pause screen shows the keyboard quit key. [3402]

## Saves

- Saves are plain numbered files (`1.sav`, `2.sav` …) in the saves folder, with no memory card limit. [2400]
- The save list scrolls with no limit, "Create New Save" first, with menu sounds. [2401, 7206]

## PC Settings and launcher

- **PC Settings** in the options menu: a full-window page in the game's style, with Display & Graphics, PSP, PS2 and Game pages, most settings changed live. [2700–2706, 3060–3065]
- **Launcher** with settings, controls, renderer/GPU and disc choice; never starts hidden windows; in the game's language. [3000, 3050–3055, 3065]
- Graphics Mode PS2 / PSP / Recommended; flashlight PS2 / PSP / Enhanced; shadow resolution and distance; brightness. [3031, 3070, 3071, 3600, 2701]
- Language change in PC Settings switches the text at once. [3022, 3023]
- Skip the intro logos. [2600]
- Pick the game disc easily: drop the ISO on `play.bat` or pick it when asked; it is checked and remembered. [7400]
- Exes carry plain placeholder icons; Import Icons takes the real ones from your own disc, without editing any exe. [7402, 7404]
- The last 20 game logs are kept in `logs\backup`. [7100]
- Level Select, including boss jumps (boss rush). [1017, 4862]

## PSP extras (optional, experimental)

- Import PSP Files from your own PSP copy for PSP rooms, models, props, shadows and sounds. [3010, 3011, 3300–3311, 4430, 4431]
- The PSP tool is a single exe; no Python needed. [3400, 3401, 3500, 3501, 4100, 4101]
- PSP flashlight, shadows and Travis/item models, set in their own PC Settings page. [3020, 3030, 4420]

## Linux

- `build.sh` builds the game on Linux, from any mount point, with the SDL3 window and Vulkan. [6500–6506]
- AppImage with a "Launcher or Play?" prompt. [3800, 3801]

## Building

- One script, nothing to install: `build.bat` downloads Clang (llvm-mingw), CMake, Ninja and Python into `.tools`. [2200, 2201]
- Faster full builds (unity batches, shared headers). [6201, 6202]
- No DLLs next to the game; debug tools live in an optional DLL that release builds leave out. [3900, 6400–6407]
- Optional Tracy profiler build (`set TRACY=1`). [6629]
- Built exes carry no folder or user names from the build machine.

## Not in this repository

- The HD versions of the game's own letters and main-menu words are made from game art, so they are left out. They may come later as an optional mod. The new open-licence fonts above replace them.
