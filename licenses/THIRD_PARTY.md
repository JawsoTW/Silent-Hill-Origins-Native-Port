# Third-party code and licences

This project is licensed under the **GNU General Public License v3.0** (`LICENSE` in the top folder).
Everything it builds on uses a licence that can be combined with GPL-3.0; each keeps its own licence and notices.

## In this repository

| Code | Licence | With GPL-3.0 |
| --- | --- | --- |
| `runtime/`: started as a copy of [PS2Recomp](https://github.com/ran-j/PS2Recomp)'s runtime | MIT (`PS2Recomp-LICENSE.txt` here, and `runtime/THIRD_PARTY_LICENSE.txt`) | Compatible. The MIT notice must stay with the code, and it does. |
| `hd_fonts/buttons/`: HD button prompts and keyboard keys, drawn for this project by script | this project's (GPL-3.0) | — |
| `hd_fonts/font_*_new.*`: HD letters drawn from Spectral and M PLUS 1p | SIL Open Font License 1.1 (`hd_fonts/new_letters/OFL-*.txt`) | Compatible (the fonts' own licence travels with them) |
| `hd_fonts/controls/`: controller picture, drawn for this project | this project's (GPL-3.0) | — |
| SMAA shader (`runtime/core/src/lib/gfx/third_party/smaa/`), from [iryoku/smaa](https://github.com/iryoku/smaa) | MIT | Compatible (notice kept with the file) |
| FXAA pass in `runtime/core/src/lib/ps2_runtime.cpp`, written out for GLSL after NVIDIA's FXAA 3.11 (Timothy Lottes; console version) | Copyright (C) 2010, 2011 NVIDIA Corporation, provided as is with NVIDIA's disclaimer (full notice in `NVIDIA-FXAA-3.11-NOTICE.txt` here) | Notice kept; NVIDIA gives no separate licence terms |
| FSR 1 upscaling and sharpening (EASU / RCAS) in `runtime/core/src/lib/ps2_runtime.cpp`, written out for GLSL from AMD's [FidelityFX FSR 1](https://github.com/GPUOpen-Effects/FidelityFX-FSR) (`ffx_fsr1.h`) | MIT, Copyright (c) 2021 Advanced Micro Devices, Inc. (full notice in `AMD-FidelityFX-FSR1-LICENSE.txt` here) | Compatible (notice kept) |

## Downloaded by the build (not stored here)

The build fetches each one at a pinned version:

| Library / tool | Version | Licence | With GPL-3.0 | Fetched by |
| --- | --- | --- | --- | --- |
| [librw](https://github.com/aap/librw) | commit 18532c2 | MIT | Compatible | build.bat / build.sh (git) |
| [SDL3](https://github.com/libsdl-org/SDL) | 3.2.26 | zlib | Compatible | CMake |
| [Dear ImGui](https://github.com/ocornut/imgui) | v1.92.7-docking | MIT | Compatible | CMake |
| [glslang](https://github.com/KhronosGroup/glslang) | 16.5.0 | BSD-3, Apache-2.0, MIT, GPL-3.0+ with Bison exception (mixed) | Compatible | CMake |
| [SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross) | vulkan-sdk-1.4.363.0 | Apache-2.0 | Compatible with GPL-3.0 (not with GPL-2.0) | CMake |
| [FFmpeg](https://ffmpeg.org/) (MPEG-2 decoder only) | see `runtime/core/cmake/ffmpeg/` | LGPL-2.1+ (GPL-2.0+ if built with its GPL parts) | Compatible either way | CMake |
| [zstd](https://github.com/facebook/zstd) | 1.5.6 | BSD-3 (dual BSD/GPL-2.0) | Compatible | CMake |
| [zlib](https://github.com/madler/zlib) | 1.3.1 | zlib | Compatible | CMake |
| [Tracy](https://github.com/wolfpld/tracy) (only with TRACY=1) | v0.13.1 | BSD-3 | Compatible | CMake |
| [sse2neon](https://github.com/DLTcollab/sse2neon) (ARM builds only) | v1.9.1 | MIT | Compatible | CMake |
| [raylib](https://github.com/raysan5/raylib) (Android build only) | 5.5 | zlib | Compatible | CMake |

Linked into the Windows exes by the toolchain: llvm-mingw's libc++/libunwind (Apache-2.0 with LLVM exception),
the mingw-w64 runtime and winpthreads (permissive: ZPL / MIT-style). All compatible.

Build tools only (not part of the program): [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) 20261117,
[CMake](https://cmake.org/), [Ninja](https://ninja-build.org/), [Zig](https://ziglang.org/), [Python](https://www.python.org/),
[appimagetool](https://github.com/AppImage/appimagetool).

When sharing a build (sho.exe, launcher.exe, psp_tool.exe or the AppImage), GPL-3.0 asks that you also offer the
matching source (this repository at that version) and include `LICENSE` and this folder.

## The game

Silent Hill: Origins itself is not covered by any of this. No game files are included, and the decompiled code
in `decomp/` is a hand-written study of the original program for preservation and interoperability. See the
Legal section of the README.
