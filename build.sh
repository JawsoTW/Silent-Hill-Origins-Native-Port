#!/bin/bash
# sho-origins-native build (Linux). Log: build/build_console.log
#   runtime/ + base/patches + ports -> build/pc/sho, the game from its hand-written code (decomp/) (port 5559).
#   bash build.sh   (no ELF is needed to build since port 5559)
#   bash build.sh /path/to/game.iso   also keeps that .iso as the game's disc (port 7400); bash play.sh plays
#   Each step shows on screen as "[N/4] name  percent  time"; the full output goes to the log (tools/run_step.py).
#
#   Nothing needs installing with the package manager (port 2204), the same as build.bat. The first run downloads
#   into .tools (about 180 MB, once): Zig 0.15.2 (used only as a C/C++ compiler: Clang 20 with its own C library
#   headers, so no gcc or build-essential), CMake 3.31.12, Ninja 1.13.2, Python 3.14 and the X11 headers the window
#   code needs (libX11, libXext, libXrandr, libXrender, libXinerama, libXcursor, libXi, libXfixes, xorgproto).
#   Each download is checked against its SHA-256. The build lives in .tools/out-zig.
#   Still needed from the system: bash, git, curl or wget, tar with xz, and to run the game an X11/XWayland desktop
#   with OpenGL (libGL.so.1, libX11.so.6: every Linux desktop and the Steam Deck have them).
#   SYSTEMCC=1 bash build.sh for the old way: the system's cc/c++, cmake, ninja and python3, and .tools/out.
#
#   Build type: RelWithDebInfo with plain -O2 and no debug info, like build.bat. the CMake Release type adds
#   whole-program optimization: over 9,000 files that link ran over an hour on every rebuild.
# port 7400: bash build.sh /path/to/game.iso also keeps that .iso as the game's disc once the build is done (its full
# path is taken here, before the build moves into the project folder)
ISOARG=
case "$1" in *.[iI][sS][oO]|*.[bB][iI][nN]) [ -f "$1" ] && ISOARG="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")" ;; esac
C=$(cd "$(dirname "$0")" && pwd -P); cd "$C" || exit 1
# port 6501: the build always sees the project through one fixed path, whatever the drive is mounted at today
# (/run/media/you/disk/... one day, ~/.mnt/disk/... the next). CMake keeps the full path in .tools/out-zig and refused
# to build when it changed ("CMakeCache.txt directory ... is different"). A link in ~/.cache/sho-origins-native points
# at the folder that holds this project (so ../sho-decomp's librw is reached through it too) and is repointed on every
# run, so a new mount point needs no rebuild. Without a home folder to put the link in, the real path is used as before.
STABLE="${XDG_CACHE_HOME:-$HOME/.cache}/sho-origins-native/folders"
# (not when the link itself would sit inside that folder, e.g. a project right in the home folder: paths would loop)
STABLEROOT=
case "$STABLE/" in "$(dirname "$C")/"*) STABLE= ;; esac
if [ -n "$STABLE" ] && [ -n "$HOME" ] && mkdir -p "$STABLE" 2>/dev/null && ln -sfn "$(dirname "$C")" "$STABLE/parent" 2>/dev/null \
   && [ -f "$STABLE/parent/$(basename "$C")/build.sh" ]; then
  C="$STABLE/parent/$(basename "$C")"; cd "$C" || exit 1
  STABLEROOT=$(dirname "$STABLE")
fi
mkdir -p build
LOG=build/build_console.log
# one build at a time in this folder (ports 2201/2204): build/build.lock stays locked for the whole build, so a second
# build.sh stops before touching anything (two at once undo each other's files). The lock goes away by itself when
# the build ends, even after a crash or a closed terminal, so it never needs deleting by hand.
exec 9>build/build.lock
if command -v flock >/dev/null 2>&1 && ! flock -n 9; then
  echo "Another build is already running in this folder (build/build.lock is in use). Wait for it to finish."
  exit 1
fi
echo "sho-origins-native build started $(date)" > "$LOG"
# port 6502: Zig's linker opens every object file of the game at once (about 3,800 with the hand-written functions),
# more than the usual 1,024 open files a terminal allows ("ProcessFdQuotaExceeded" at the last link). The limit for
# this build only is raised as far as the system lets a user (the hard limit; most desktops allow 500,000 or more)
NOFILE=$(ulimit -Sn 2>/dev/null); NOFILEMAX=$(ulimit -Hn 2>/dev/null)
[ "$NOFILEMAX" = "unlimited" ] && NOFILEMAX=1048576
if [ "$NOFILE" != "unlimited" ] && [ "${NOFILE:-0}" -eq "${NOFILE:-0}" ] 2>/dev/null && [ "${NOFILEMAX:-0}" -eq "${NOFILEMAX:-0}" ] 2>/dev/null \
   && [ "$NOFILE" -lt "$NOFILEMAX" ]; then
  ulimit -Sn "$NOFILEMAX" 2>/dev/null || ulimit -Sn 65536 2>/dev/null
fi
echo "open files allowed: $(ulimit -Sn) (was $NOFILE, most $NOFILEMAX)" >> "$LOG"
if [ "$(ulimit -Sn)" != "unlimited" ] && [ "$(ulimit -Sn)" -lt 8192 ] 2>/dev/null; then
  echo "  note: only $(ulimit -Sn) open files allowed here; the last link may fail (ProcessFdQuotaExceeded)."
  echo "  If it does, raise the open-file limit (the nofile hard limit in /etc/security/limits.conf) and try again."
fi

fail() { echo "$*"; echo "$*" >> "$LOG"; echo "Build FAILED: see $LOG"; exit 1; }
TAREXTRA=()
# port 6500: SDL3 (patch 4841) stopped this build twice: its Vulkan parts need the xcb headers ("xcb/xcb.h not found"),
# and its X11 window code, finding the headers but not the X11 extension libraries, half-configured itself and did not
# compile ("typedef redefinition ... XGenericEventCookie"). The window, keys and pads are still raylib's, and SDL3 is
# only the game's sound (patch 5200) and sdl3_check, so SDL3's own window code is left out here: its sound, pads and
# rumble are unchanged, and sdl3_check's window test fails on Linux. Needs redoing when the window moves to SDL3.
# (SYSTEMCC=1 builds keep it all: the system's headers and libraries are used there)
# port 6601: the window is SDL3's now (raylib on its SDL backend), so SDL3's X11 window code is back on. Its checks
# link test programs against libX11, so the link stand-ins below now carry the few names they look for, and the
# X11 extension libraries SDL3 opens while running (Xext, Xcursor, Xi, Xfixes, Xrandr, Xss) get stand-ins too; with
# OpenGL's headers (gl_headers, from libglvnd) SDL3 builds its desktop OpenGL (GLX) as well as EGL. All of them are
# opened from the desktop's own copies when sho starts, as before. Wayland desktops run it through XWayland (the
# Steam Deck too); SDL3's own Wayland code, Vulkan and KMSDRM stay off for now.
# port 6505 (12-05: raylib gone, 6610-6619; SDL_GPU renderers, 6620s): SDL3's Vulkan is on again, for RENDERER
# VULKAN (and SDL_GPU) on Linux; RENDERER OPENGL uses the GLX/EGL above. SDL3's X11 Vulkan code names three xcb types
# (Vulkan's own vulkan_xcb.h needs xcb/xcb.h): xcb_headers below writes that one small header; libvulkan.so.1 and
# the GPU's Vulkan driver are the desktop's own, opened when sho starts. Wayland stays off in this build (it needs
# wayland-scanner and the Wayland protocol files at build time): Wayland desktops and the Steam Deck run sho through
# XWayland. SDL_VIDEO_DRIVER=wayland can't be used with this build; SYSTEMCC=1 builds get SDL3's Wayland when the
# system has its development files.
SDLLINUX=(-DSDL_VULKAN=ON -DSDL_RENDER_VULKAN=ON -DSDL_GPU=ON -DSDL_X11=ON -DSDL_WAYLAND=OFF -DSDL_KMSDRM=OFF)

# fetch "what" URL SHA256 FINALDIR TOPDIR CHECKFILE   download an archive once into FINALDIR (TOPDIR = the archive's own
# top folder, or . when the files sit at its top), checked against its SHA-256; skipped when FINALDIR/CHECKFILE exists
fetch() {
  [ -e "$4/$6" ] && return 0
  echo "  downloading $1 ..."
  echo "downloading $2" >> "$LOG"
  mkdir -p .tools/dl
  local name="${2##*/}"; local arc=".tools/dl/${name//%2B/+}"
  if command -v curl >/dev/null 2>&1; then
    curl -sS -L --fail --retry 3 -o "$arc" "$2" >> "$LOG" 2>&1 || fail "download failed: $2 (internet connection?)"
  elif command -v wget >/dev/null 2>&1; then
    wget -nv -O "$arc" "$2" >> "$LOG" 2>&1 || fail "download failed: $2 (internet connection?)"
  else
    fail "curl or wget is needed for the downloads into .tools"
  fi
  local sum
  if command -v sha256sum >/dev/null 2>&1; then sum=$(sha256sum "$arc"); else sum=$(shasum -a 256 "$arc"); fi
  [ "${sum%% *}" = "$3" ] || { rm -f "$arc"; fail "$arc: SHA-256 is not the expected one, download deleted (try again)"; }
  echo "  unpacking $arc ..."
  rm -rf .tools/_unpack; mkdir -p .tools/_unpack
  case "$arc" in
    *.zip) "$PY" -I -c 'import sys,zipfile; zipfile.ZipFile(sys.argv[1]).extractall(sys.argv[2])' "$arc" .tools/_unpack \
             >> "$LOG" 2>&1 || fail "could not unpack $arc" ;;
    *)     tar -xf "$arc" -C .tools/_unpack "${TAREXTRA[@]}" >> "$LOG" 2>&1 || fail "could not unpack $arc (are xz and bzip2 installed?)" ;;
  esac
  rm -rf "$4"; mkdir -p "$(dirname "$4")"
  if [ "$5" = "." ]; then mv .tools/_unpack "$4"; else mv ".tools/_unpack/$5" "$4"; rm -rf .tools/_unpack; fi
  [ -e "$4/$6" ] || fail "$arc unpacked but $6 is missing"
  rm -f "$arc"
}

# ---------------------------------------------------------------------------------------------------------------
# Zig's Clang (default, port 2204): everything downloaded into .tools on the first run, nothing installed
tools_zig() {
  [ "$(uname -m)" = "x86_64" ] || fail "only x86-64 Linux is supported (this is $(uname -m))"
  T="$C/.tools"
  # (port 6500: Ninja in its own ninja-1.13.2-linux folder: build.bat keeps the Windows ninja.exe in ninja-1.13.2, and
# sharing that folder made each script delete and download the other's Ninja on every switch between Windows and Linux)
  # port 6502: Zig and CMake live outside the project, in ~/.cache/sho-origins-native/tools (TL), when 6501's fixed path
  # is in use. Both name themselves by their real path (CMake in the build files, Zig for its own C library headers
  # in every object's header list), so with them on the moving drive every mount change made ninja recompile the
  # whole game (14 minutes) and called a CMake that was gone. Downloaded again once there (about 100 MB)
  local TL="$T"; [ -n "$STABLEROOT" ] && TL="$STABLEROOT/tools"
  local PYDIR="$T/python-3.14.10" CMAKEDIR="$TL/cmake-3.31.12-linux-x86_64" NINJADIR="$T/ninja-1.13.2-linux"
  ZIG="$TL/zig-x86_64-linux-0.15.2"; X11H="$T/x11-headers-2026.1"; ALSAH="$T/alsa-headers-1.2.14"
  GLH="$T/gl-headers-glvnd-1.7.0" # (port 6601)
  PULSEH="$T/pulse-headers-17.0" # (port 6509)
  [ -n "$PY" ] || PY="$PYDIR/bin/python3"
  fetch "Python (75 MB)" https://github.com/astral-sh/python-build-standalone/releases/download/20261110/cpython-3.14.10%2B20261110-x86_64-unknown-linux-gnu-install_only.tar.gz \
    3fe0d7c0538eb5d190c34582992d26230532551355cbd789fabc6591621cfc07 "$PYDIR" python bin/python3
  fetch "CMake (52 MB)" https://github.com/Kitware/CMake/releases/download/v3.31.12/cmake-3.31.12-linux-x86_64.tar.gz \
    0dc2e9a6860f06bf10bd8fadc03e35d9eeb4df46e33763a7e480e987758f385c "$CMAKEDIR" cmake-3.31.12-linux-x86_64 bin/cmake
  fetch "Ninja (1 MB)" https://github.com/ninja-build/ninja/releases/download/v1.13.2/ninja-linux.zip \
    5749cbc4e668273514150a80e387a957f933c6ed3f5f11e03fb30955e2bbead6 "$NINJADIR" . ninja
  chmod +x "$NINJADIR/ninja"
  fetch "Zig (Clang, 51 MB)" https://ziglang.org/download/0.15.2/zig-x86_64-linux-0.15.2.tar.xz \
    02aa270f183da276e5b5920b1dac44a63f1a49e55050ebde3aecc9eb82f93239 "$ZIG" zig-x86_64-linux-0.15.2 zig
  x11_headers
  alsa_headers
  gl_headers # (port 6601)
  xcb_headers # (port 6505)
  pulse_headers # (port 6509)
  # cc/c++/ar/ranlib wrappers around zig; target glibc 2.28 (2018), so sho runs on any Linux from then on and only
  # Zig's own C library headers are used, never the system's
  local W="$T/zig-wrappers"; mkdir -p "$W" "$T/zig-cache"
  for t in cc c++; do printf '#!/bin/sh\nexec "%s/zig" %s -target x86_64-linux-gnu.2.28 -Wno-date-time "$@"\n' "$ZIG" "$t" > "$W/$t"; done
  for t in ar ranlib; do printf '#!/bin/sh\nexec "%s/zig" %s "$@"\n' "$ZIG" "$t" > "$W/$t"; done
  chmod +x "$W"/*
  export ZIG_GLOBAL_CACHE_DIR="$T/zig-cache" ZIG_LOCAL_CACHE_DIR="$T/zig-cache"
  # (CMAKE_LINK_DEPENDS_USE_LINKER=OFF: zig's linker has no --dependency-file; no rpath, so sho never looks in .tools;
  # --strip-debug: Zig's own C++ library comes with debug info, which would make sho far bigger)
  # libGL.so / libX11.so to link against: empty stand-ins with the real libraries' names (libGL.so.1, libX11.so.6),
  # which the desktop's own copies replace when sho starts (raylib's GLFW opens X11 and GL itself while running)
  local S="$T/link-stubs"
  # (port 6601: libXss.so is the last one made: without it, all are made again, with the names SDL3's X11 checks link)
  if [ ! -e "$S/libGL.so" ] || [ ! -e "$S/libX11.so" ] || [ ! -e "$S/libXss.so" ]; then
    mkdir -p "$S"
    printf 'void sho_link_stub(void) {}\nvoid XNextEvent(void) {}\nvoid XGetEventData(void) {}\nvoid XFreeEventData(void) {}\nvoid XkbLookupKeySym(void) {}\nvoid XIAllowTouchEvents(void) {}\n' > "$S/stub.c"
    local lib
    for lib in libGL.so:libGL.so.1 libX11.so:libX11.so.6 libXext.so:libXext.so.6 libXcursor.so:libXcursor.so.1 \
               libXi.so:libXi.so.6 libXfixes.so:libXfixes.so.3 libXrandr.so:libXrandr.so.2 libXss.so:libXss.so.1; do
      "$W/cc" -shared -o "$S/${lib%%:*}" -Wl,-soname,"${lib##*:}" "$S/stub.c" >> "$LOG" 2>&1 || fail "zig could not build $S/${lib%%:*}"
    done
    rm -f "$S/stub.c"
  fi
  # port 6500: the same kind of stand-in for ALSA's libasound.so.2. SDL3 (the game's sound since patch 5200) only
  # builds a sound driver whose headers and library it finds; without one it had only its silent "dummy" driver on
  # Linux. With these it builds its ALSA driver, which opens the desktop's own libasound.so.2 while running (PipeWire
  # and PulseAudio desktops, the Steam Deck too, pass ALSA through to them)
  if [ ! -e "$S/libasound.so.2" ]; then
    mkdir -p "$S"; echo 'void sho_link_stub(void) {}' > "$S/stub.c"
    "$W/cc" -shared -o "$S/libasound.so.2" -Wl,-soname,libasound.so.2 "$S/stub.c" >> "$LOG" 2>&1 || fail "zig could not build $S/libasound.so.2"
    rm -f "$S/stub.c"
  fi
  # port 6509 (12-20, the tester on Linux: "some sounds sound choppy"; Windows is fine): SDL3 here had ALSA as its only
  # sound driver (build log: SDL_PULSEAUDIO / SDL_PIPEWIRE "Wanted: ON): OFF", no headers for them), so on a PipeWire or
  # PulseAudio desktop the game's sound went through the ALSA compatibility layer, where SDL's small ALSA periods
  # break up. Windows plays through WASAPI. Now SDL3 also gets its PulseAudio driver (PipeWire desktops answer it
  # through pipewire-pulse), which it picks before ALSA: PulseAudio's headers (pulse_headers), a libpulse.so.0 stand-in
  # (given to SDL as PULSE_LIB, so it opens the desktop's own libpulse.so.0 by that name while running, as ALSA's), and a libpulse.pc that
  # SDL's pkg-config check finds through a pkg-config wrapper that sees only .tools (so a build never picks up whatever
  # -dev packages one PC happens to have). Without pkg-config/pkgconf on the system: ALSA only, as before
  PKGW=; PKGC=$(command -v pkg-config || command -v pkgconf)
  if [ -n "$PKGC" ]; then
    if [ ! -e "$S/libpulse.so.0" ]; then
      mkdir -p "$S"; echo 'void sho_link_stub(void) {}' > "$S/stub.c"
      "$W/cc" -shared -o "$S/libpulse.so.0" -Wl,-soname,libpulse.so.0 "$S/stub.c" >> "$LOG" 2>&1 || fail "zig could not build $S/libpulse.so.0"
      rm -f "$S/stub.c"
    fi
    mkdir -p "$PULSEH/pkgconfig"
    printf 'prefix=%s
includedir=%s/include
libdir=%s

Name: libpulse
Description: PulseAudio Client Interface (headers only, for SDL3)
Version: 17.0
Libs: -L${libdir} -lpulse
Cflags: -I${includedir} -D_REENTRANT
' \
      "$PULSEH" "$PULSEH" "$S" > "$PULSEH/pkgconfig/libpulse.pc"
    PKGW="$T/pkg-config-sho"
    printf '#!/bin/sh
PKG_CONFIG_LIBDIR="%s" PKG_CONFIG_PATH= PKG_CONFIG_SYSROOT_DIR= exec "%s" "$@"
' "$PULSEH/pkgconfig" "$PKGC" > "$PKGW"
    chmod +x "$PKGW"
  else
    echo "  (no pkg-config on this system: the game's sound uses ALSA only; install pkgconf for PulseAudio/PipeWire sound)"
  fi
  export PATH="$CMAKEDIR/bin:$NINJADIR:$PATH"
  for t in cmake ninja; do command -v $t >/dev/null 2>&1 || fail "$t not found after the downloads into .tools"; done
  command -v git >/dev/null 2>&1 || fail "git not found: install git (the one tool build.sh can't download)"
  OUT=.tools/out-zig-sho; SUF=_zig_sho; COMPILERNAME="Zig 0.15.2 Clang"
  COMPILERARGS=(-DCMAKE_C_COMPILER="$W/cc" -DCMAKE_CXX_COMPILER="$W/c++" -DCMAKE_AR="$W/ar" -DCMAKE_RANLIB="$W/ranlib"
    -DCMAKE_INCLUDE_PATH="$X11H/include" -DCMAKE_LIBRARY_PATH="$S"
    -DOpenGL_GL_PREFERENCE=LEGACY -DOPENGL_gl_LIBRARY="$S/libGL.so" -DOPENGL_INCLUDE_DIR="$X11H/include"
    -DOPENGL_GLX_INCLUDE_DIR="$X11H/include" -DCMAKE_LINK_DEPENDS_USE_LINKER=OFF
    -DCMAKE_SKIP_BUILD_RPATH=ON -DCMAKE_EXE_LINKER_FLAGS=-Wl,--strip-debug
    -DCMAKE_CXX_FLAGS_RELWITHDEBINFO="-O2 -DNDEBUG$PREFIXMAP" -DCMAKE_C_FLAGS_RELWITHDEBINFO="-O2 -DNDEBUG$PREFIXMAP"
    -DSDL_ALSA=ON -DSDL_ALSA_SHARED=ON -DALSA_INCLUDE_DIR="$ALSAH/include" -DALSA_LIBRARY="$S/libasound.so.2"
    -DASOUND_LIB="$S/libasound.so.2" "${SDLLINUX[@]}" -DCMAKE_POLICY_DEFAULT_CMP0168=NEW
    -DSDL_PULSEAUDIO=ON -DSDL_PULSEAUDIO_SHARED=ON ${PKGW:+"-DPKG_CONFIG_EXECUTABLE=$PKGW" "-DPULSE_LIB=$S/libpulse.so.0"}
    -U__pkg_config_checked_PC_PULSEAUDIO # (port 6509: PulseAudio looked for again, also in a build folder from before)
    -DCMAKE_REQUIRED_INCLUDES="$X11H/include;$GLH/include") # (port 6601: SDL3's X11 and OpenGL checks)
  "$ZIG/zig" cc --version >> "$LOG" 2>&1
  cmake --version >> "$LOG" 2>&1
}

# the X11 headers raylib's GLFW needs (it opens the libraries itself at run time, so only headers): from the X.Org
# releases, header folders only, plus the three headers their configure scripts would write
x11_headers() {
  [ -e "$X11H/include/X11/extensions/Xrandr.h" ] && return 0
  local XU=https://xorg.freedesktop.org/releases/individual u
  rm -rf "$X11H.part"; mkdir -p "$X11H.part/include"
  while read -r what sha; do
    u=$XU/lib/$what.tar.xz; [ "$what" = xorgproto-2026.1 ] && u=$XU/proto/$what.tar.xz
    fetch "$what headers" "$u" "$sha" "$T/_x11/$what" . "$what/include"
    cp -R "$T/_x11/$what/$what/include/." "$X11H.part/include/"
  done <<'EOF'
xorgproto-2026.1 f9bfe4a9ed8c8ab9d2a3b0d49797f046052dadd06b7a8b45dbffaffb137e8290
libX11-1.8.14 bbc78c46217174655c2b32b138ad119f3ac15f50808b4d0b3a2677a4b1afc950
libXext-1.3.7 6c643c7035cdacf67afd68f25d01b90ef889d546c9fcd7c0adf7c2cf91e3a32d
libXrender-0.9.13 3fe88c609df6782e1e7af2e4de36b2563d70cd70ff7dcb1cda561ad64912bb64
libXrandr-1.5.5 72b922c2e765434e9e9f0960148070bd4504b288263e2868a4ccce1b7cf2767a
libXinerama-1.1.6 d00fc1599c303dc5cbc122b8068bdc7405d6fcb19060f4597fc51bd3a8be51d7
libXfixes-6.0.2 39f115d72d9c5f8111e4684164d3d68cc1fd21f9b27ff2401b08fddfc0f409ba
libXi-1.8.4 ddd6057b89a91903bc2f884d55c8467440906945e482c36547260dff28661afc
libXcursor-1.2.3 fde9402dd4cfe79da71e2d96bb980afc5e6ff4f8a7d74c159e1966afb2b2c2c0
EOF
  local I="$X11H.part/include/X11"
  sed -e 's/#undef XTHREADS/#define XTHREADS 1/' -e 's/#undef XUSE_MTSAFE_API/#define XUSE_MTSAFE_API 1/' "$I/XlibConf.h.in" > "$I/XlibConf.h"
  sed -e 's/@USE_FDS_BITS@/__fds_bits/' "$I/Xpoll.h.in" > "$I/Xpoll.h"
  sed -e 's/#undef XCURSOR_LIB_MAJOR/#define XCURSOR_LIB_MAJOR 1/' -e 's/#undef XCURSOR_LIB_MINOR/#define XCURSOR_LIB_MINOR 2/' \
      -e 's/#undef XCURSOR_LIB_REVISION/#define XCURSOR_LIB_REVISION 3/' "$I/Xcursor/Xcursor.h.in" > "$I/Xcursor/Xcursor.h"
  find "$X11H.part/include" \( -name '*.in' -o -name 'Makefile*' -o -name '*.am' \) -delete
  rm -rf "$X11H" "$T/_x11"; mv "$X11H.part" "$X11H"
}

# ALSA's headers for SDL3's ALSA sound driver (port 6500): alsa-lib's include folder, which its release already has
# complete (asoundlib.h and version.h made), installed as include/alsa like /usr/include/alsa. The rest of alsa-lib
# and its one link (include/alsa -> ., which an NTFS drive may not take) are left in the archive
alsa_headers() {
  [ -e "$ALSAH/include/alsa/asoundlib.h" ] && return 0
  TAREXTRA=(--exclude=alsa-lib-1.2.14/include/alsa alsa-lib-1.2.14/include)
  fetch "ALSA headers" https://www.alsa-project.org/files/pub/lib/alsa-lib-1.2.14.tar.bz2 \
    be9c88a0b3604367dd74167a2b754a35e142f670292ae47a2fdef27a2ee97a32 "$T/_alsa" alsa-lib-1.2.14 include/asoundlib.h
  TAREXTRA=()
  rm -rf "$ALSAH.part"; mkdir -p "$ALSAH.part/include/alsa"
  cp -R "$T/_alsa/include/." "$ALSAH.part/include/alsa/"
  find "$ALSAH.part/include" \( -name 'Makefile*' -o -name '*.in' \) -delete
  rm -rf "$ALSAH" "$T/_alsa"; mv "$ALSAH.part" "$ALSAH"
}

# OpenGL's headers for SDL3's desktop OpenGL on X11 (port 6601): GL/gl.h, glext.h, glx.h, glxext.h and KHR/ from
# libglvnd's release (the headers Linux desktops install); headers only, the desktop's own libGL is opened at run time
gl_headers() {
  # (port 6505: also copied into the X11 headers folder, the one SDL3 compiles with: from $GLH alone SDL3's checks
  # passed but its X11 OpenGL code did not compile, "GL/glx.h file not found")
  if [ -e "$GLH/include/GL/glx.h" ]; then
    [ -e "$X11H/include/GL/glx.h" ] || cp -R "$GLH/include/GL" "$GLH/include/KHR" "$X11H/include/"
    return 0
  fi
  fetch "OpenGL headers" https://gitlab.freedesktop.org/glvnd/libglvnd/-/archive/v1.7.0/libglvnd-v1.7.0.tar.gz \
    2b6e15b06aafb4c0b6e2348124808cbd9b291c647299eaaba2e3202f51ff2f3d "$T/_glvnd" libglvnd-v1.7.0 include/GL/glx.h
  rm -rf "$GLH.part"; mkdir -p "$GLH.part/include"
  cp -R "$T/_glvnd/include/GL" "$T/_glvnd/include/KHR" "$GLH.part/include/"
  rm -rf "$GLH" "$T/_glvnd"; mv "$GLH.part" "$GLH"
  cp -R "$GLH/include/GL" "$GLH/include/KHR" "$X11H/include/"
}

# port 6509: PulseAudio's client headers for SDL3's PulseAudio sound driver: pulseaudio-17.0's src/pulse folder as
# include/pulse (only its headers), plus version.h, which PulseAudio's own build writes from version.h.in
pulse_headers() {
  [ -e "$PULSEH/include/pulse/version.h" ] && return 0
  TAREXTRA=(pulseaudio-17.0/src/pulse)
  fetch "PulseAudio headers" https://www.freedesktop.org/software/pulseaudio/releases/pulseaudio-17.0.tar.xz \
    053794d6671a3e397d849e478a80b82a63cb9d8ca296bd35b73317bb5ceb87b5 "$T/_pulse" pulseaudio-17.0 src/pulse/pulseaudio.h
  TAREXTRA=()
  rm -rf "$PULSEH.part"; mkdir -p "$PULSEH.part/include/pulse"
  cp "$T/_pulse/src/pulse/"*.h "$PULSEH.part/include/pulse/"
  sed -e 's/@PA_MAJOR@/17/g' -e 's/@PA_MINOR@/0/g' -e 's/@PA_API_VERSION@/12/' -e 's/@PA_PROTOCOL_VERSION@/35/' \
    "$T/_pulse/src/pulse/version.h.in" > "$PULSEH.part/include/pulse/version.h"
  rm -rf "$PULSEH" "$T/_pulse"; mv "$PULSEH.part" "$PULSEH"
}

# port 6505: the one xcb header SDL3's Vulkan needs, written into the X11 headers folder. Only the three types
# Vulkan's vulkan_xcb.h uses, with libxcb's own definitions (an opaque connection, 32-bit window and visual ids);
# nothing of libxcb is called by sho, so nothing else of it is needed
xcb_headers() {
  [ -e "$X11H/include/xcb/xcb.h" ] && return 0
  mkdir -p "$X11H/include/xcb"
  cat > "$X11H/include/xcb/xcb.h" <<'XCB'
/* sho port 6505: the part of libxcb's xcb.h that Vulkan's vulkan_xcb.h uses (see build.sh) */
#ifndef __XCB_H__
#define __XCB_H__
#include <stdint.h>
typedef struct xcb_connection_t xcb_connection_t;
typedef uint32_t xcb_window_t;
typedef uint32_t xcb_visualid_t;
#endif
XCB
}

# -ffile-prefix-map: source paths baked into the program (__FILE__, asserts) start at "." instead of this folder,
# so a build carries no user or folder names (left out when the folder's path has a space: compiler flags are split there)
PREFIXMAP=; [[ "$C" == *" "* ]] || PREFIXMAP=" -ffile-prefix-map=$C=."
# SYSTEMCC=1: the system's compiler, cmake, ninja and python3, as before 2204 (.tools/out)
tools_system() {
  for t in cc c++ cmake ninja git python3; do command -v $t >/dev/null 2>&1 || fail "$t not found (SYSTEMCC=1 uses the system's tools)"; done
  [ -n "$PY" ] || PY=python3
  OUT=.tools/out-sho; SUF=_sho; COMPILERNAME="system $(c++ --version | head -1)"
  COMPILERARGS=(-DCMAKE_CXX_FLAGS_RELWITHDEBINFO="-O2 -DNDEBUG$PREFIXMAP" -DCMAKE_C_FLAGS_RELWITHDEBINFO="-O2 -DNDEBUG$PREFIXMAP"
    -DCMAKE_POLICY_DEFAULT_CMP0168=NEW)
  c++ --version >> "$LOG" 2>&1
  cmake --version >> "$LOG" 2>&1
}

# ---------------------------------------------------------------------------------------------------------------
# port 6504: no ELF lookup any more (port 5559 builds the game from the hand-written code alone; 6500's
# tools/elf_path_linux.txt is no longer read)

if [ "$SYSTEMCC" = "1" ]; then
  echo "[1/4] Checking tools (system cc, cmake, ninja, git, Python)"
  echo "=== [1/4] tools: system compiler (SYSTEMCC=1)" >> "$LOG"
  tools_system
else
  echo "[1/4] Checking tools (Clang, CMake, Ninja, Python, X11 headers: downloaded into .tools on the first run)"
  echo "=== [1/4] tools: Zig Clang" >> "$LOG"
  tools_zig
fi
"$PY" -c "import sys" >/dev/null 2>&1 || fail "Python at \"$PY\" does not run"
echo "python: $PY" >> "$LOG"
step() { "$PY" tools/run_step.py "$LOG" "$@" || fail "step $1 failed"; }

# port 5559 (12-04, no PS2Recomp left): the runtime is the project's own runtime/ folder plus base/patches and
# ports/ (tools/prepare.py runtime) in .tools/runtime; nothing is cloned or fetched, and there is no recompiler
P=.tools/runtime
[ -f runtime/BASE_VERSION.txt ] || fail "runtime/ is missing (port 5559): copy it from the Windows project folder"
# librw (aap/librw 18532c2) draws the game: .tools/librw, fetched below on the first build
LIBRW=
[ -f .tools/librw/rw.h ] && LIBRW="$C/.tools/librw"
# port 6506 (12-05): since 6613 the game can't be built without librw, and a fresh folder has none: fetch the same
# commit (18532c2) with git into .tools/librw (git, not a download: GitHub's archive links can be refused by proxies)
if [ -z "$LIBRW" ]; then
  echo "  fetching librw 18532c2 with git ..."
  rm -rf .tools/librw.tmp && git init -q .tools/librw.tmp >> "$LOG" 2>&1 &&
    git -C .tools/librw.tmp fetch -q --depth 1 https://github.com/aap/librw 18532c2e13efbc1aa43f0b00b4459831f9414de0 >> "$LOG" 2>&1 &&
    git -C .tools/librw.tmp -c advice.detachedHead=false checkout -q FETCH_HEAD >> "$LOG" 2>&1 &&
    [ -f .tools/librw.tmp/rw.h ] || fail "could not fetch librw (git, internet connection?)"
  rm -rf .tools/librw; mv .tools/librw.tmp .tools/librw; LIBRW="$C/.tools/librw"
fi
echo "librw: $LIBRW" >> "$LOG"
# port 6506 (12-05): runtime/ comes from Windows with CRLF files, and many ports were made against them. Git for
# Windows has core.autocrlf=true, so its git apply matches LF patches to CRLF files; Linux git doesn't ("patch does not
# apply" at 5560). Give prepare.py's git the same setting, only for this step (added to any GIT_CONFIG_* already set).
GC=${GIT_CONFIG_COUNT:-0}
step 2/4 "Preparing the runtime (base + ports)" -- env GIT_CONFIG_COUNT=$((GC + 1)) "GIT_CONFIG_KEY_$GC=core.autocrlf" "GIT_CONFIG_VALUE_$GC=true" "$PY" tools/prepare.py runtime "$P"
"$PY" tools/prepare.py fixtimes decomp base tools >> "$LOG" 2>&1
# the hand-written game functions (decomp/src, compiled one by one, most of a full build) are left out while
# build/pc/decomp.ini switches them all off ("use = none"); DECOMP=1 bash build.sh builds them in anyway
# port 5559: the game IS the hand-written code now, so it is always built in
DECOMPDIR="$C/decomp"
# port 6500: -DPS2X_ENABLE_DEBUG_UI=ON, no longer OFF (ON is build.bat's default; said out loud so an older .tools/out-zig
# that has OFF kept in its CMake cache gets it too): without Dear ImGui the launcher (port
# 3000, which needs rlImGui) was never built on Linux, so make_appimage.sh stopped with "the launcher isn't built",
# and the game had no debug panel
# port 6501: a CMake cache made through another path (an older build.sh, before the fixed path above) can't be used:
# that build folder alone (.tools/out-zig or .tools/out) is deleted and made again, once
if [ -f "$OUT/CMakeCache.txt" ]; then
  CACHEDSRC=$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "$OUT/CMakeCache.txt")
  if [ -n "$CACHEDSRC" ] && [ "$CACHEDSRC" != "$C/$P" ]; then
    echo "  $OUT was made from $CACHEDSRC, not $C/$P: deleting it, so this build is a full one"
    echo "port 6501: $OUT was made from $CACHEDSRC, deleted" >> "$LOG"
    rm -rf "$OUT" "build/cmake$SUF.stamp"
  fi
fi
# ports 6201 / 6202 (12-03), as build.bat (port 6500 brought them here): the hand-written functions build with
# ps2x_decomp.h precompiled and in unity batches (decomp/README_BUILD.md); DECOMP_PCH=0 or DECOMP_UNITY=0 bash build.sh
# turns one off. The unity scan lists the files that must compile on their own (decomp/UNITY_SKIP.txt, rewritten only
# when it changes)
DECOMPPCH=ON; [ "$DECOMP_PCH" = "0" ] && DECOMPPCH=OFF
DECOMPUNITY=OFF; [ "$DECOMP_UNITY" = "1" ] && DECOMPUNITY=ON  # GitHub copy: decomp files are merged (tools/merge_decomp.py), so no unity batches by default
if [ -n "$DECOMPDIR" ]; then
  [ "$DECOMPUNITY" = "ON" ] && "$PY" tools/decomp_unity_scan.py decomp >> "$LOG" 2>&1
  echo "hand-written functions: precompiled header $DECOMPPCH, unity batches $DECOMPUNITY"
  echo "hand-written functions: precompiled header $DECOMPPCH, unity batches $DECOMPUNITY" >> "$LOG"
fi
CMAKEARGS=(-S "$P" -B "$OUT" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo "${COMPILERARGS[@]}" -DCMAKE_CXX_FLAGS=-msse4.1
  -DPS2X_NO_RECOMPILED=ON -DPython3_EXECUTABLE="$PY" -DPS2X_DECOMP_DIR="$DECOMPDIR" -DPS2X_LIBRW_DIR="$LIBRW"
  -DPS2X_ENABLE_DEBUG_UI=ON -DPS2X_ENABLE_SCCACHE=OFF -DPS2X_ENABLE_AGRESSIVE_LOGS=OFF -DPS2X_RUNNER_UNITY_BUILD_BATCH_SIZE=8
  -DPS2X_DECOMP_PCH=$DECOMPPCH -DPS2X_DECOMP_UNITY=$DECOMPUNITY)
# cmake only runs when $OUT has no build.ninja yet or these settings changed; otherwise ninja re-runs it by itself
# when a CMakeLists.txt or a decomp file list changes
printf '%s\n' "${CMAKEARGS[@]}" > "build/cmake_args$SUF.txt"
# port 6502: CMake writes its own real path into the build (as it finds itself, past the fixed path of 6501), and
# ninja calls it to re-check the build; after the drive moved that path is gone ("cmake: not found", code 127). When
# the cmake in the cache isn't this one, cmake re-runs (a few seconds; nothing recompiles for it)
CMAKEREAL=$(readlink -f "$(command -v cmake)" 2>/dev/null)
CMAKECACHED=$(sed -n 's/^CMAKE_COMMAND:INTERNAL=//p' "$OUT/CMakeCache.txt" 2>/dev/null)
# port 6502: the downloads the runtime's CMake fetches (SDL3, raylib, FFmpeg...) are put in place by CMake itself
# (policy CMP0168 NEW), not by a small CMake build of their own per download (_deps/*-subbuild): those held the
# drive's real path too, and the next cmake run after the drive moved stopped ("CMakeCache.txt directory ... is
# different"). Old */-subbuild folders from before are deleted; the downloaded sources stay
for SB in "$OUT"/_deps/*-subbuild; do
  [ -d "$SB" ] && rm -rf "$SB" && echo "port 6502: removed $SB" >> "$LOG"
done
if [ -f "$OUT/build.ninja" ] && [ "$CMAKECACHED" != "$CMAKEREAL" ]; then
  echo "cmake moved ($CMAKECACHED -> $CMAKEREAL): configuring again" >> "$LOG"
  rm -f "build/cmake$SUF.stamp"
fi
# port 6507 (12-20): build/pc must exist before cmake runs. The runtime's CMake only adds its copy steps into the game
# folder (debug/libsho_debug.so, debug/sho_autotest + autotest/, launcher, gamedata/hd_fonts) when it finds
# "build/pc/.." as a folder; Windows reads that path even with no build\pc yet, Linux doesn't, so a fresh Linux build
# put none of them in build/pc. A build folder made without those steps is configured once more
mkdir -p build/pc
if [ -f "$OUT/build.ninja" ] && ! grep -q "port 6400: debug tools" "$OUT/build.ninja"; then
  echo "port 6507: $OUT has no copy steps into build/pc: configuring again" >> "$LOG"
  rm -f "build/cmake$SUF.stamp"
fi
if [ -f "$OUT/build.ninja" ] && "$PY" tools/prepare.py stamp check "build/cmake$SUF.stamp" "$C/build/cmake_args$SUF.txt" "$C/$P/.sho_clean_base" >/dev/null 2>&1; then
  echo "[3/4] Configuring   skipped, settings unchanged"; echo "[3/4] skipped: cmake settings unchanged" >> "$LOG"
else
  step 3/4 "Configuring (cmake)" -- cmake "${CMAKEARGS[@]}"
  "$PY" tools/prepare.py stamp write "build/cmake$SUF.stamp" "$C/build/cmake_args$SUF.txt" "$C/$P/.sho_clean_base"
fi
# port 5559: nothing to recompile (the recompiler and its steps are gone); ps2x_memgate (port 1009) is Windows-only
step 4/4 "Building the game (sho)" -- ninja -C "$OUT" sho_game
EXE=$(find "$OUT" -name sho_game -type f | head -1)
[ -n "$EXE" ] || fail "sho_game not found under $OUT"
mkdir -p build/pc
cp -f "$EXE" build/pc/sho || fail "could not copy sho: is the game still running?"
# shared libraries next to the runner (SYSTEMCC=1 builds with a shared FFmpeg), if any
find "$(dirname "$EXE")" -maxdepth 1 -name '*.so*' ! -name 'libsho_debug*' -exec cp -f {} build/pc/ \;
# port 7920: psp_tool goes to build/pc/tools (its CMake post-build step copies it there when it is linked; this copies
# it on every build, as build.bat does), so build/pc works on its own. An old build/pc/psp_tool is moved (not
# deleted) to build/old_tools/<time>, so nothing finds a stale copy
PT=$(find "$OUT" -name psp_tool -type f -perm -u+x 2>/dev/null | head -1)
if [ -n "$PT" ]; then
  mkdir -p build/pc/tools
  cp -f "$PT" build/pc/tools/psp_tool || echo "  could not copy tools/psp_tool (is it running?)"
fi
# port 11100: the launcher's Import PSP Files and Play check scripts beside it (as build.bat copies import_psp.bat and
# psp_check.bat), with Windows line ends taken out (a runtime from Windows can have them)
for s in import_psp psp_check; do
  if [ -f "$P/core/src/launcher/tools/$s.sh" ]; then
    mkdir -p build/pc/tools
    tr -d '\r' < "$P/core/src/launcher/tools/$s.sh" > build/pc/tools/$s.sh && chmod +x build/pc/tools/$s.sh || echo "  could not copy tools/$s.sh"
  fi
done
# port 6507: the launcher copied on every build too, as build.bat does (port 7700); the debug tools library goes in
# build/pc/debug (where the game looks for it), not next to sho (left out of the *.so copy above)
LA=$(find "$OUT" -name launcher -type f -perm -u+x 2>/dev/null | head -1)
[ -n "$LA" ] && { cp -f "$LA" build/pc/launcher || echo "  could not copy launcher (is it running?)"; }
DBG=$(find "$OUT" -name libsho_debug.so -type f 2>/dev/null | head -1)
if [ -n "$DBG" ]; then
  mkdir -p build/pc/debug && cp -f "$DBG" build/pc/debug/ || echo "  could not copy debug/libsho_debug.so"
fi
if [ -f build/pc/psp_tool ]; then
  OLDTOOLS="build/old_tools/$(date +%Y%m%d_%H%M%S)"
  echo "  moving the old build/pc/psp_tool to $OLDTOOLS (psp_tool is in build/pc/tools now) ..."
  mkdir -p "$OLDTOOLS" && mv -f build/pc/psp_tool "$OLDTOOLS/" >> "$LOG" 2>&1
fi
echo "compiler: $COMPILERNAME" >> "$LOG"
echo BUILD_FINISHED >> "$LOG"
echo "Build finished: build/pc/sho"
# port 7400: the game disc. An .iso given to build.sh is checked to be Silent Hill Origins (US, SLUS_217.31) and kept as
# iso= in build/pc/sho_pc.ini; with none given and no disc kept yet, play.sh asks once (zenity/kdialog, or typed in
# the terminal). Not when nobody is at the terminal or NOPAUSE=1, so unwatched builds never wait
if [ -f play.sh ]; then
  if [ -n "$ISOARG" ]; then
    bash play.sh disc "$ISOARG"
  elif [ -t 0 ] && [ "$NOPAUSE" != "1" ]; then
    bash play.sh disc
  fi
fi
