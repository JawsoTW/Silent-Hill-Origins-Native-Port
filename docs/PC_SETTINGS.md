# PC Settings

This file lists every setting in the game's **PC Settings** screen and in the **launcher**. Both edit the same settings file, so a change in one shows up in the other.

The in-game screen and the launcher have the same five pages: **Video**, **Graphics**, **PSP**, **PS2** and **Game** (port 9100 split the old Display & Graphics page in two). The launcher also has a **Disc** tab.

- **Default** is the value used when the settings file doesn't set it.
- **"Next start"** means the change takes effect the next time the game starts.

Last updated 12-12 (up to patch 9100).

---

## Video

### Display

| Setting | Choices | Default | What it does |
|---|---|---|---|
| ASPECT RATIO | 4:3, 5:4, 3:2, 5:3, 16:9, 16:10, 21:9, 32:9 | 16:9 | The screen's shape. 4:3, 5:4, 3:2 and 5:3 use the game's own 4:3 mode. 16:9 and the wider shapes use its widescreen mode. |
| RESOLUTION | The sizes your screen reports for that shape | 1280 wide | The size of the window, or the screen mode in EXCLUSIVE. Greyed out in BORDERLESS, where it shows the screen's own size (the size the game really draws at). |
| FULLSCREEN | OFF, BORDERLESS, EXCLUSIVE | OFF | **OFF** shows a window. **BORDERLESS** fills the screen at the screen's own size without changing it (fast alt-tab). **EXCLUSIVE** switches the screen to the RESOLUTION picked; Windows puts the desktop back when the game closes, even after a crash. Saved as fullscreen=0/1/2 (old ON loads as BORDERLESS). |
| VSYNC | OFF, ON | OFF | Waits for the screen's refresh. This stops tearing but adds a little delay. |
| FPS LIMIT | 30, 60, 90, 120, 144, 160, 240, UNLIMITED | 60 | How often the window is redrawn. The game itself always runs at 60. |
| FRAME PACING | PS2, PSP | PS2 | **PS2** runs the game at 30 frames a second like the PS2, with smooth in-between frames. **PSP** runs it at 60 like the PSP, where Travis turns faster (port 8100). |
| BRIGHTNESS | PS2, PSP 1, PSP 2, PSP 3, PSP 4 | PS2 | PS2 shows the picture as the PS2 draws it. PSP 1 to 4 are the PSP version's brightness slider steps, from a little brighter (1) to the brightest (4). |

### Rendering

| Setting | Choices | Default | What it does |
|---|---|---|---|
| RENDERER | Windows: OPENGL, DIRECTX 9, VULKAN, DIRECTX 12. Linux: OPENGL, VULKAN | OPENGL | The graphics system that draws the game (port 6600). Only OPENGL works in this version; the others are listed greyed out (NOT READY YET) in the launcher and can't be picked until their update lands. Next start. Saved as `graphics_api=`. |
| GPU | AUTOMATIC, then every graphics chip found when the game starts, by name | AUTOMATIC | Which graphics chip draws the game (port 6600). AUTOMATIC picks the fastest (on a laptop, the separate graphics card). Only graphics chips are listed. On Windows the choice goes through Windows' own per-game graphics setting for sho.exe; on Linux through the driver's PRIME settings. Next start. Saved as `gpu=` (auto, or vendor:device:number). A chip that's gone (an unplugged external card) falls back to AUTOMATIC. |
| RENDER SCALE | PS2, 2X, 3X, 4X, 5X, AUTO | AUTO | The most detail the 3D is drawn at. PS2 is the PS2's 512x448. 2X to 5X are that size times 2 to 5. AUTO matches your resolution. |
| ANTI-ALIASING | OFF, FXAA, SMAA, SSAA 1.5X, SSAA 2X | OFF | Smooths jagged edges. FXAA is the lightest, SMAA sharper for a little more. SSAA 1.5X and 2X are smoothest, but heavy. Changes at once. |
| UPSCALING | OFF, FSR ULTRA QUALITY, FSR QUALITY, FSR BALANCED, FSR PERFORMANCE | OFF | Draws the 3D smaller and brings it up to the screen with AMD FSR 1: faster on weak PCs. QUALITY is sharpest, PERFORMANCE fastest. ULTRA QUALITY draws the 3D at 77 % per side (the lightest saving, closest to native). RENDER SCALE still caps the size. Turns SSAA off. Changes at once. |
| FSR SHARPNESS | OFF, LOW, MEDIUM, HIGH, MAX | HIGH | How much FSR sharpens the picture after bringing it up. OFF leaves it soft, MAX is the crispest. Only with UPSCALING on (greyed otherwise). Changes at once. |

---

## Graphics

### How It Looks

| Setting | Choices | Default | What it does |
|---|---|---|---|
| GRAPHICS MODE | PS2, PSP, RECOMMENDED | RECOMMENDED (on a first start) | Sets the whole look at once. **PS2** is the PS2 version as it was: nothing from the PSP, BUG FIXES on, the PS2 flashlight, ROOM LIGHTING PS2, SOFTENING on, SHADOW RESOLUTION PS2, SHADOW DISTANCE PS2. **PSP** is the PSP version's own: every PSP switch on, BUG FIXES on, the PSP flashlight, ROOM LIGHTING PSP, SOFTENING off, SHADOW RESOLUTION PS2, SHADOW DISTANCE PS2. It needs the PSP files. **RECOMMENDED** keeps the PS2's rooms and models, adds the PSP's sound effects, extra props, effects, longer endings and sky domes where the PSP files are there, and uses the ENHANCED flashlight and ROOM LIGHTING PS2, with SHADOW RESOLUTION MEDIUM, SHADOW DISTANCE HIGH, and SOFTENING off. Brightness and the display settings are never changed. The mode isn't saved: it's worked out from the settings, and shows CUSTOM when you've changed one. A first start (no settings file yet) begins in RECOMMENDED. |
| FLASHLIGHT | PS2, PSP, ENHANCED | ENHANCED | **PS2** is the original flashlight. **PSP** is the PSP version's light. **ENHANCED** is lit per pixel, with shadows. Old settings files that had BRIGHT now load as ENHANCED. |
| ROOM LIGHTING | PS2, PSP | PS2 | How the dark (torch) rooms themselves are lit, whichever flashlight is on. **PS2** is the PS2's darker way. **PSP** is the PSP's brighter way. Takes effect at once and needs no PSP files. The PSP light colours are their own setting (PSP > LIGHT COLORS). |
| FILM GRAIN | ON, OFF | ON | The game's film grain over the picture. The same switch as Extra Options' NOISE (taken off there), always available, no need to beat the game. Changes at once. |
| RENDER DISTANCE | NORMAL, X2, X3, ZONE | NORMAL | How far you can see outdoors. NORMAL is the game's own. X2 and X3 push the view and its fog out 2 and 3 times. ZONE shows the whole area (port 6700). |

### Shadows

| Setting | Choices | Default | What it does |
|---|---|---|---|
| SHADOW RESOLUTION | PS2, LOW, MEDIUM, HIGH | PS2 | How fine the flashlight's shadows are, for every flashlight. **PS2** is the PS2's own shadow map size for each room. **LOW**, **MEDIUM** and **HIGH** make it 2, 3 and 4 times finer. Never greyed out. An older saved value loads as PS2 with the PS2 or PSP flashlight; with ENHANCED, old HIGH loads as HIGH and anything else as MEDIUM. |
| SHADOW EDGES | PS2, SOFT | PS2 | Only for the ENHANCED flashlight (greyed out otherwise). **PS2** keeps the shadows' edges blurred the PS2's way. **SOFT** makes them sharp near the object and softer the farther the shadow falls. |
| SHADOW DISTANCE | PS2, LOW, MEDIUM, HIGH | PS2 | How far from you the flashlight's shadows reach and stay firm. PS2 is the PS2's distance; HIGH reaches farthest. |

---

## PSP

These settings turn on parts of the PSP version. Settings that need files from the PSP version are greyed out and locked until you add the files with **Import PSP Files** on the launcher's Disc tab.

> Right now the native build can't apply TEXTURES, SKY DOMES, ROOMS, CHARACTER MODELS or ITEM MODELS. The PSP files are imported, but the part that turns them into game data isn't in the native project yet. Those switches save but change nothing until it is.

### How It Looks

| Setting | Choices | Default | Needs PSP files | What it does |
|---|---|---|---|---|
| LIGHT COLORS | OFF, ON | OFF | Yes (lighting) | Uses the PSP version's light colours and lamps in every area. Takes effect from the next area loaded. |
| EFFECTS | OFF, ON | OFF | Yes (lighting) | Uses the PSP version's fog and glow (bloom). Takes effect from the next area loaded. |
| TEXTURES | OFF, ON | OFF | Yes (geometry) | Uses the PSP version's redrawn textures wherever they fit the PS2's models. Next start. |
| CHARACTER SHADOWS | OFF, ON | OFF | No | The round shadow under characters. ON draws it the PSP way, lighter and with a hard edge. OFF keeps the PS2's soft one. This is not the flashlight's shadows. |
| SKY DOMES | OFF, ON | OFF | Yes (geometry) | Adds the night sky domes that only the PSP version has. Next start. |
| CUTSCENES | OFF, ON | OFF | Yes (movies) | Plays the PSP version's longer ending movies. |

### Rooms And Models

| Setting | Choices | Default | Needs PSP files | What it does |
|---|---|---|---|---|
| GEOMETRY | OFF, ON | OFF | Yes (geometry) | Adds the PSP version's extra props to the rooms. You can't bump into them. Next start. |
| ROOMS | OFF, ON | OFF | Yes (geometry) | Replaces the PS2's rooms with the PSP version's whole rooms. Collision stays the PS2's. Next start. |
| CHARACTER MODELS | OFF, ON | OFF | Yes (geometry) | Uses the PSP version's characters, Travis included, with their own skeletons, faces and animations. Next start. |
| ITEM MODELS | OFF, ON | OFF | Yes (geometry) | Uses the PSP version's models for items you pick up and for objects in the rooms. Next start. |

### Sound

| Setting | Choices | Default | Needs PSP files | What it does |
|---|---|---|---|---|
| SOUNDS | OFF, ON | ON | Yes (sound) | Uses the PSP version's sound effects. The PS2's music is kept. Next start. |

---

## PS2

Things only the PS2 version does.

| Setting | Choices | Default | What it does |
|---|---|---|---|
| SOFTENING | OFF, ON | OFF | ON blurs fire, ash and other effects slightly, as on a PS2, so their thin edges fade the same way. |

---

## Game

### Fixes

| Setting | Choices | Default | What it does |
|---|---|---|---|
| BUG FIXES | OFF, ON | ON | Fixes bugs in the PS2 version itself, with no PSP files needed. Examples are the first nurse's blood pool and the sanitarium stairway wall. Next start. |

### Controls

| Setting | Choices | Default | What it does |
|---|---|---|---|
| BUTTON ICONS | PS2, PLAYSTATION, XBOX 360 | PS2 | The button pictures shown in the game's prompts. PS2 is the game's own. |
| START SKIPS INTRO | OFF, ON | ON | Start (Enter) skips the logo movie before the main menu. |

### Items

| Setting | Choices | Default | What it does |
|---|---|---|---|
| PICKUPS IN 3D | PS2, ALL | PS2 | What you see when you pick something up. **PS2** shows only key items in 3D, and everything else as a text box, as the PS2 does. **ALL** shows every item (health, ammo, weapons too) on the key items' 3D screen. Takes effect at once. |

### Language

| Setting | Choices | Default | What it does |
|---|---|---|---|
| LANGUAGE | ASK AT START, ENGLISH, FRANÇAIS, ITALIANO, DEUTSCH, ESPAÑOL | ASK AT START | The game's language. ASK AT START shows the game's language screen at boot. Changing it in game switches the text, PC Settings and the main menu right away. |

### Level Select

| Setting | Choices | Default | What it does |
|---|---|---|---|
| START AREA | OFF (normal start), or any of 32 areas from START OF GAME to FINAL BOSS | OFF | For testing: a new game starts in this area. Choose New Game after setting it. |
| STARTING ITEMS | OFF, ON | ON | With START AREA set, you start with the keys, weapons, ammo and health a player would have by then. |

---

## Launcher only

| Where | What it does |
|---|---|
| Disc tab | Picks the game disc (ISO) the game runs from. |
| Disc tab: Import PSP Files | Copies the PSP version's files in, which unlocks the greyed-out PSP settings. |
| Launcher language | The launcher's own text follows the LANGUAGE setting (English when it is ASK AT START). |

## Settings that are no longer shown

| Setting | Now |
|---|---|
| FAST LOADING | Removed (port 4897): loading always runs as fast as the PC can. |
| RANDOM NUMBERS | Always ACCURATE, so fire, smoke and fog spread the way they do on a PS2. The FAST choice was removed (port 3061). |
| FLASHLIGHT: BRIGHT | Removed (port 2153). Saved BRIGHT becomes ENHANCED. |
| GRAPHICS MODE: MIX | Removed (port 3071). RECOMMENDED took its place and keeps its PSP extras. |
| HD FONTS, HD BUTTONS | Removed (port 3072). Always HD with the NATIVE renderers in every mode: the game's letters, the main menu's words and the PlayStation / Xbox button pictures. |
| HD MENU BACKGROUNDS | Removed (port 2807). The menus always show the game's own backgrounds. An old hd_backgrounds= line in sho_pc.ini is ignored. |
| LIGHT SMOOTHING | Removed (ports 2167 / 3074): the flashlight looks right without it. |
| PSP: SHADOWS | Renamed CHARACTER SHADOWS (port 3076). |

## Test switches (not on the screens)

| Setting | Choices | What it does |
|---|---|---|
| `renderer=` | gpu, gpu+librw, librw, librw-alone, cpu | The old RENDERER line (old GS renderer vs the new one). Off the screens since port 6600, kept for tests until the old GS goes. |
