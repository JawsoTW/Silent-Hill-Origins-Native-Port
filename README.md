# Silent Hill: Origins – Native PC Port

An unofficial, fan-made native PC port of **Silent Hill: Origins** (PS2, SLUS-21731), built from a full decompilation of the game.

> **No game files are included.** You need your own legally obtained copy of the PS2 disc (an ISO dumped from your own disc) to play.

## What it is

- **Fully decompiled:** the PS2 game code (EE) and sound/IO processor code (IOP) have been rewritten as readable C, matching the original game's behaviour.
- **Native, not emulated:** the game runs as a normal PC program. There's no emulator and no recompiler.
- **Modern stack:** SDL3 for window, input and audio, and librw for drawing.

## Features

- **Renderers:** OpenGL and Vulkan (Windows and Linux), DirectX 9 and DirectX 12 (Windows). Pick your GPU by name in the launcher or in PC Settings.
  > ⚠️ **Experimental:** Vulkan, DirectX 9 and DirectX 12 are still experimental and may show graphics glitches, crashes or slowdowns. OpenGL is the most tested choice.
- **Any resolution and aspect ratio:** 16:9 menus with a custom border, plus a dedicated 4:3 mode.
- **Graphics modes:** PS2, PSP and Enhanced. The flashlight, shadows and room lighting can each be set to PS2, PSP or Enhanced.
- **PSP extras (optional):** import files from your own PSP copy for PSP rooms, props and effects.
  > ⚠️ **Experimental:** PSP mode and the PSP extras are still a work in progress. Some things may look wrong or not work yet.
- **Bug Fixes toggle:** fixes for bugs in the original game, which you can turn off for a pure PS2 experience.
- **Controllers:** Xbox and PlayStation pads with matching button prompts, plus full keyboard and mouse support in menus.
- **Quality of life:** skip intro logos, fast loading, numbered log backups, and a launcher with settings and controls.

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

- Start the **launcher**. It has the game settings, controls, renderer and GPU choice. Press **Play** to start the game, or run `sho.exe` directly to skip the launcher.
- Controllers work right away; button prompts match your pad (Xbox or PlayStation). Keyboard and mouse work in every menu; keys can be changed on the launcher's Controls tab.
- In game, **PC Settings** in the options menu has most of the same settings as the launcher, so you can change things without restarting.
- Saves are kept as numbered `.sav` files in `build/pc/gamedata/saves/`. The game log is `build\pc\logs\sho_run.log`, with older ones in `logs\backup\`.

## What's new compared to the PS2 game

**Launcher**
- Settings, graphics, sound and controls in one window before the game starts.
- Renderer choice (OpenGL, Vulkan, DirectX 9, DirectX 12) and GPU choice by name. ⚠️ Vulkan, DirectX 9 and DirectX 12 are experimental.
- Import PSP Files for the PSP extras.
- On Linux, an optional "Launcher or Play?" prompt when the AppImage starts.

**Graphics**
- Any resolution, windowed, borderless or exclusive fullscreen.
- 16:9 widescreen with 16:9 menus on a red border, or a 4:3 mode that uses the game's original 4:3 menus and main menu.
- Graphics Mode PS2, PSP or Recommended; flashlight PS2, PSP or Enhanced.
- HD button prompts (Xbox and PlayStation).

**Gameplay and menus**
- Bug Fixes toggle for bugs in the original game.
- Full keyboard and mouse support in menus, including the inventory, map, elevator and puzzle screens.
- Controller vibration, matching button prompts, and a quit key hint on the pause screen.
- Option to skip the intro logos.
- Level Select with boss jumps (boss rush).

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
| `decomp/src/` | The game's code (PS2 EE side), decompiled by hand into readable C++, one function per file named by its original address. |
| `decomp/iop/` | The decompiled IOP modules (sound, pad, memory card, disc streaming). |
| `decomp/include/`, `decomp/runtime/` | Helpers the decompiled code uses, and the table that hooks every function in. |
| `decomp/notes/`, `decomp/*.md` | Notes per batch of functions, the full function list (`FUNCTIONS.md`) and known differences from the PS2 (`RECOMP_QUIRKS.md`). |
| `runtime/` | The PC side: memory and threads, the GS/VU1 drawing, librw and the renderers (OpenGL, Vulkan, DirectX 9/12), sound, files and disc reading, controllers, the launcher, the PSP file tool and the optional debug tools. |
| `tools/` | Build helpers called by the build scripts (`prepare.py`, `run_step.py`), the VU1 block lists, the DLL check and the signing scripts. |
| `hd_fonts/buttons/` | The HD button prompt pictures, drawn for this project (no game art). |
| `docs/` | PC Settings reference, how the game's systems work, PS2-vs-PSP differences, the disc's code files, and the full history of every change (`PATCH_HISTORY.md`). |
| `licenses/` | Licences of the code this builds on (the project's own licence is `LICENSE`, GPL-3.0). |

Optional HD fonts and HD main-menu words are made from the game's own letters, so they are not part of this repository; they will come later as an optional mod.

## FAQ

**My antivirus flagged sho.exe or launcher.exe.** New, unsigned game builds sometimes get a false warning. Nothing here runs hidden command windows or PowerShell, and no exe edits itself or another exe. Compare the file's SHA-256 with the one listed for the release (Windows: `certutil -hashfile sho.exe SHA256`; Linux: `sha256sum sho`), and if it matches, add an exception or report the false positive to your antivirus maker.

**Why do the exes have a plain red 0 icon?** The released exes carry no game art. Press Import Icons in the launcher's Disc tab to take the icons from your own disc: the game and launcher windows use them, and Desktop and Start menu shortcuts are made with them.

## Status

The game is playable start to finish. Remaining bugs are being fixed from playthroughs. Planned next: a performance pass, then a plain-C cleanup of the hand-written code, mod support, and possible handheld ports.

## Credits and thanks
This project stands on the work of these open-source projects:
- **[PS2Recomp](https://github.com/ran-j/PS2Recomp)** (ran-j): the static recompiler the port started from. It got the game running on PC first, and its runtime was the base the native code grew from before the project moved off it.
- **[librw](https://github.com/aap/librw)** (aap): the open RenderWare reimplementation that does all the game's 3D and 2D drawing.
- **[SDL3](https://github.com/libsdl-org/SDL)**: window, input, controllers, audio, and SDL_GPU for the Vulkan and DirectX 12 renderers (DirectX 9 uses the project's own layer).
- **[glslang](https://github.com/KhronosGroup/glslang)** and **[SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross)** (Khronos): shader compiling for Vulkan and DirectX 12.
- **[FFmpeg](https://ffmpeg.org/)**: playback of the game's MPEG-2 movies.
- **[Dear ImGui](https://github.com/ocornut/imgui)** (Omar Cornut): the launcher and debug panels.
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
