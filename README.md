# Silent Hill: Origins – Native PC Port

An unofficial, fan-made native PC port of **Silent Hill: Origins** (PS2, SLUS-21731), built from a full decompilation of the game.

> **No game files are included.** You need your own legally obtained copy of the PS2 disc (an ISO dumped from your own disc) to play.

## What it is

- **Fully decompiled:** the PS2 game code (EE) and sound/IO processor code (IOP) have been rewritten as readable C, matching the original game's behaviour.
- **Native, not emulated:** the game runs as a normal PC program. There's no emulator and no recompiler.
- **Modern stack:** SDL3 for window, input and audio, and librw for drawing.

## Features

- **Renderers:** OpenGL and Vulkan (Windows and Linux), DirectX 9 (Windows). Pick your GPU by name in the launcher or in PC Settings.
  > ⚠️ **Experimental:** Vulkan and DirectX 9 are still experimental and may show graphics glitches, crashes or slowdowns. OpenGL is the most tested choice.
- **Smooth frame pacing:** the game keeps its original 30 frames a second while the PC draws smooth in-between frames, up to your monitor's refresh rate. A PSP pacing choice runs the game itself at 60.
- **Any resolution and aspect ratio:** windowed, borderless or exclusive fullscreen; gameplay fills the whole window, menus keep their shape with plain black around them, and a 4:3 mode follows the game's own 4:3 layout.
- **Image quality:** anti-aliasing (FXAA, SMAA, SSAA 1.5x / 2x), FSR upscaling with a sharpness setting, render scale, and a Clarity setting for the 3D world.
- **Graphics mode:** one GRAPHICS MODE setting: PS2, PSP or RECOMMENDED (the default, a mix of both). The flashlight can be PS2, PSP or Enhanced, with shadow resolution and distance settings.
- **New graphics options:** weather (falling ash and blood rain), colour grading, HDR (Vulkan), new fog looks and ground fog, ambient occlusion, reflections, texture filtering, surface detail, model rounding, cutscene depth of field and field of view. Most are off by default.
- **New ways to play:** New Game difficulty (NORMAL, HARD, EXTREME 1-10), New Game Plus, Boss Rush, Survival, a music player, a model viewer, and a Randomizer tab in the launcher with shareable seeds.
- **Mods:** drop a mod's folder into the `mods` folder; the launcher's Mods tab turns mods on and off.
- **PSP extras (optional):** import files from your own PSP copy for PSP rooms, models, props and sounds.
  > ⚠️ **Experimental:** PSP mode and the PSP extras are still a work in progress. Some things may look wrong or not work yet.
- **Bug Fixes toggle:** fixes for bugs in the original game, which you can turn off for a pure PS2 experience.
- **Controls:** Xbox and PlayStation pads, plus full keyboard and mouse in every menu. Button icons switch on their own to match what you're using (PlayStation, Xbox or keyboard keys in your keyboard layout). Every control can be changed on the in-game Controls page or in the launcher.
- **Languages:** English, French, Italian, German, Spanish and Japanese, all from your own disc. The game's text uses new open-licence look-alike fonts.
- **Updates:** the launcher checks for new releases when it opens and can update the game in place with **Update now**, without touching your saves, settings or PSP files. The version is shown in the launcher and on the main menu.
- **Quality of life:** skip intro logos, plain save files with no memory card limit, save backups, separate music / effects / cutscene volume, bigger subtitles with a dark box, numbered log backups, and a launcher with every setting.

## Installation

**Windows**
1. Download or clone this repository to a folder (for example your Desktop).
2. Dump your own PS2 disc of Silent Hill: Origins to an ISO (US version, SLUS-21731).
3. Run `build.bat`. The first build downloads its tools and libraries into `.tools` and takes a while; later builds are quicker.
4. When it says `Build finished`, drop your ISO on `play.bat` (or just run `play.bat` and pick the ISO when it asks). The ISO is checked and remembered, so next time a double-click is enough. You can also start `build\pc\launcher.exe` and pick the disc on its Disc tab.

**Linux**
1. Clone the repository and run `bash build.sh`.
2. Run `bash play.sh /path/to/your.iso` the first time (or `bash play.sh` and pick it). After that, `bash play.sh` is enough.
3. Optional: run `bash make_appimage.sh` for a single `Silent_Hill_Origins-x86_64.AppImage`. Put your ISO next to the AppImage and run it.

The ISO can also go in `build/pc/gamedata/`, where the game finds it by itself.

**Optional PSP extras:** open the launcher and use **Import PSP Files** with your own PSP copy of the game. Features that need PSP files are greyed out until then. ⚠️ PSP features are still experimental.

## How to play

- Start the **launcher**. It has every setting, the controls, and the renderer and GPU choice. Press **Play** to start the game, or run `sho.exe` directly to skip the launcher.
- Controllers work right away, and button icons follow whatever you last used: PlayStation pad, Xbox or other pad, or keyboard and mouse. Keyboard and mouse work in every menu.
- To change controls, use **Options > Controls** in the game (a controller picture with what each button does; changes are saved at once) or the launcher's Controls tab. There is also a Japanese-style confirm/cancel toggle (Circle confirms).
- In game, **PC Settings** in the options menu has most of the same settings as the launcher, so you can change things without restarting. Insert shows the FPS counter with memory use.
- Saves are kept as numbered `.sav` files in `build/pc/gamedata/saves/`, with no limit on how many. The game log is `build\pc\logs\sho_run.log`, with older ones in `logs\backup\`.

## What's new compared to the PS2 game

The full list, grouped by area, is in [CHANGELOG.md](CHANGELOG.md). Highlights:


**Launcher**
- Every setting, the controls and the disc in one window before the game starts, in the game's language.
- Renderer choice (OpenGL, Vulkan, DirectX 9) and GPU choice by name. ⚠️ Vulkan and DirectX 9 are experimental.
- Checks for new releases and updates the game with one button (saves and settings are kept).
- Import PSP Files for the PSP extras, and Import Icons to take the exe icons from your own disc.
- On Linux, an optional "Launcher or Play?" prompt when the AppImage starts.

**Graphics and smoothness**
- Smooth in-between frames over the game's 30 frames a second (PS2 pacing), or PSP pacing at 60.
- Any resolution, windowed, borderless or exclusive fullscreen; gameplay always fills the window.
- 16:9 widescreen, or a 4:3 mode that uses the game's own 4:3 menu layout; plain black outside the picture.
- Anti-aliasing (FXAA, SMAA, SSAA), FSR upscaling and sharpness, Clarity.
- GRAPHICS MODE PS2, PSP or RECOMMENDED (default); flashlight PS2, PSP or Enhanced.
- Weather, colour grading, HDR, fog looks, ambient occlusion, reflections, depth of field and field of view.
- No hitches from loading, shaders or model conversion: models are prepared once and cached, shaders are built at start-up.
- Much lower memory and graphics memory use than the first versions.

**Gameplay and menus**
- Bug Fixes toggle for bugs in the original game.
- Full keyboard and mouse in every menu, including the inventory, map, elevator, puzzles, yes/no boxes and the pause screen.
- In-game Controls page to change every control, with a hand-drawn controller picture.
- Automatic button icons (PlayStation, Xbox, keyboard keys in your layout and language).
- Japanese as a game language, and new open-licence fonts for all text.
- Save messages written for PC (save data, not memory cards).
- Controller vibration and a quit key hint on the pause screen.
- Option to skip the intro logos.
- Level Select with boss jumps.
- New Game difficulty, New Game Plus, Boss Rush, Survival, music player, model viewer and a Randomizer.
- Mods from the `mods` folder, with a Mods tab in the launcher.

## Building

**Windows**

```
build.bat
play.bat
```

`build.bat` downloads everything it needs (llvm-mingw Clang, CMake, Ninja, Python, and git only if it isn't installed) into `.tools`, then fetches librw and the libraries (SDL3, FFmpeg, glslang, SPIRV-Cross, Dear ImGui, zstd, zlib) at pinned versions. Visual Studio is not needed (`set MSVC=1` first to build with it anyway). Other switches: `set DEBUG_TOOLS=0` for a release build without the debug tools DLL, `set TRACY=1` for a Tracy profiler build, `set SIGN=0` to skip signing the exes with a self-made certificate.

**Linux**

```
bash build.sh
```

`make_appimage.sh` packages an AppImage.

Drop your game ISO on `play.bat` (Linux: `bash play.sh your.iso`), or pick it on the launcher's Disc tab.

## Repository layout

| Folder | What's in it |
| --- | --- |
| `decomp/src/` | The game's code (PS2 EE side), decompiled by hand into readable C++. About 75 functions per file in address order (`fns_<first>-<last>.cpp`), each under a line with its address and name; `decomp/MERGED_FILES.md` lists where each old one-function file went. |
| `decomp/iop/` | The decompiled IOP modules (sound, pad, memory card, disc streaming). |
| `decomp/include/`, `decomp/runtime/` | Helpers the decompiled code uses, and the table that hooks every function in. |
| `decomp/notes/`, `decomp/*.md` | Notes per batch of functions, the full function list (`FUNCTIONS.md`) and known differences from the PS2 (`RECOMP_QUIRKS.md`). |
| `runtime/` | The PC side: memory and threads, the GS/VU1 drawing, librw and the renderers (OpenGL, Vulkan, DirectX 9), sound, files and disc reading, controllers, the launcher, the PSP file tool and the optional debug tools. |
| `tools/` | Build helpers called by the build scripts (`prepare.py`, `run_step.py`), the VU1 block lists, the DLL check and the signing scripts. |
| `hd_fonts/` | Pictures and fonts made for this project (no game art): button prompts and keyboard keys (`buttons/`), the new letters drawn from the Spectral and M PLUS 1p fonts with their licences (`font_*_new.*`, `new_letters/`), and the Controls page drawing (`controls/`). |
| `docs/` | PC Settings reference, how the game's systems work, PS2-vs-PSP differences, the disc's code files, and the full history of every change (`PATCH_HISTORY.md`). |
| `licenses/` | Licences of the code this builds on (the project's own licence is `LICENSE`, GPL-3.0). |

The old HD fonts and HD main-menu words were made from the game's own letters, so they are not part of this repository; the new open-licence fonts replace them.

## FAQ

**My antivirus flagged sho.exe or launcher.exe.** New, unsigned game builds sometimes get a false warning. Nothing here runs hidden command windows or PowerShell, and no exe edits itself or another exe. Compare the file's SHA-256 with the one listed for the release (Windows: `certutil -hashfile sho.exe SHA256`; Linux: `sha256sum sho`), and if it matches, add an exception or report the false positive to your antivirus maker.

**Why do the exes have a plain red 0 icon?** The released exes carry no game art. Press Import Icons in the launcher's Disc tab to take the icons from your own disc: the game and launcher windows use them, and Desktop and Start menu shortcuts are made with them.

## Status

The game is playable start to finish. Remaining bugs are being fixed from playthroughs. Work in progress: ray traced / outdoor sun shadows and more of the drawing moved to the graphics card. Planned after that: a plain-C cleanup of the hand-written code and possible handheld ports.

## Credits and thanks
This project stands on the work of these open-source projects:
- **[PS2Recomp](https://github.com/ran-j/PS2Recomp)** (ran-j): the static recompiler the port started from. It got the game running on PC first, and its runtime was the base the native code grew from before the project moved off it.
- **[librw](https://github.com/aap/librw)** (aap): the open RenderWare reimplementation that does all the game's 3D and 2D drawing.
- **[SDL3](https://github.com/libsdl-org/SDL)**: window, input, controllers and audio (the renderers are the project's own, on a shared drawing base).
- **[glslang](https://github.com/KhronosGroup/glslang)** and **[SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross)** (Khronos): shader compiling for Vulkan.
- **[FFmpeg](https://ffmpeg.org/)**: playback of the game's MPEG-2 movies.
- **[Dear ImGui](https://github.com/ocornut/imgui)** (Omar Cornut): the launcher and debug panels.
- **[SMAA](https://github.com/iryoku/smaa)** (Jorge Jimenez and others): the SMAA anti-aliasing shader.
- **AMD FidelityFX Super Resolution 1** (AMD): the FSR upscaling and sharpening method.
- **[Spectral](https://github.com/productiontype/Spectral)** (Production Type) and **[M PLUS 1p](https://github.com/coz-m/MPLUS_FONTS)** (M+ FONTS Project): the fonts the new letters are drawn from (SIL Open Font License).
- **[Tracy](https://github.com/wolfpld/tracy)** (Bartosz Taudul): the optional profiler build.
- **[llvm-mingw](https://github.com/mstorsjo/llvm-mingw)** (Martin Storsjö): the Clang toolchain for Windows builds.
- **[Zig](https://ziglang.org/)**, **[CMake](https://cmake.org/)**, **[Ninja](https://ninja-build.org/)** and **[Python](https://www.python.org/)**: build tools.
- **[AppImageKit / appimagetool](https://github.com/AppImage/appimagetool)**: Linux AppImage packaging.
- **[raylib](https://github.com/raysan5/raylib)** (Ramon Santamaria): the window and drawing layer of earlier versions, now replaced by SDL3.

Each library keeps its own licence; see [`licenses/THIRD_PARTY.md`](licenses/THIRD_PARTY.md).

## AI assisted
This whole project was made with AI assistance. The decompilation, the native port, the patches, tools and documentation were written with [Claude](https://claude.ai) (Anthropic), directed, played and tested by the project's author.

## Licence

This project is licensed under the **GNU General Public License v3.0**: see [`LICENSE`](LICENSE). The libraries it builds on keep their own licences, all of which can be combined with GPL-3.0; see [`licenses/THIRD_PARTY.md`](licenses/THIRD_PARTY.md). The GPL covers this project's own code only, not Silent Hill: Origins or any of its files.

## Legal

- This is an **unofficial, non-commercial fan project**. It is not affiliated with, endorsed by or connected to Konami Digital Entertainment, Climax Studios or anyone involved in making the original game. Silent Hill is a trademark of Konami Digital Entertainment.
- **No game files are included.** The repository holds no game data, assets, executables or disc images. To play you need your own legally owned copy of the PS2 game (SLUS-21731) and an ISO you dumped from it yourself.
- **Not for sale.** Do not sell this project or anything built from it, and do not share builds bundled with game files.
- The decompiled code is written by hand to study and preserve the game and to make it run natively on modern systems.
- **Rights holders:** if you have concerns about anything in this repository, please open an issue or get in touch, and it will be dealt with promptly.
