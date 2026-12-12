# Changelog

Everything that has changed compared to the original PS2 game, and how the port got here. Grouped by area, newest work first inside each group.

This covers the code in this repository: **Beta 0.88** (12 December 2026), which is everything up to change 8146 plus the launcher updater (8800–8805), the save / load screen work (8609–8611, 9000–9010), FSR updates (8003–8006) and the film grain setting move (8007). Every item has an off switch for testing, and the full technical history of every change, with its number, is in [`docs/PATCH_HISTORY.md`](docs/PATCH_HISTORY.md). The numbers in brackets below point there.

---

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
