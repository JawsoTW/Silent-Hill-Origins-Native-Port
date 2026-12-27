#!/usr/bin/env bash
# build_windows.sh: build the WINDOWS game (sho.exe, launcher.exe, psp_tool.exe) on Linux and make the release zip.
#
# No Wine and no Windows needed: it cross-compiles with llvm-mingw's Linux release (the same llvm-mingw 20261117
# Clang that build.bat uses on Windows), so the exes match a Windows build.bat build. The first run downloads
# llvm-mingw (about 85 MB) into .tools; nothing is installed.
#
#   bash build_windows.sh            build, then make build/release-windows/SHO_Native_Port_Windows.zip
#   NOZIP=1 bash build_windows.sh    build only
#   DEBUG_TOOLS=1 bash build_windows.sh   keep the debug tools (debug/sho_debug.dll), as a normal build.bat build
#
# Output: build/pc-windows/ (the Windows game folder; the Linux build in build/pc is left alone) and
# build/release-windows/SHO_Native_Port_Windows.zip (sho.exe, launcher.exe, sdl3_check.exe, tools/psp_tool.exe,
# gamedata/hd_fonts at the top, the same layout as the Linux tar.xz).
# Needs: cmake (3.20+), ninja, git, python3, curl. build.sh's own downloaded cmake/ninja in .tools are used if
# the system has none.
set -euo pipefail
cd "$(dirname "$0")"
C="$PWD"
LOG="$C/build/build_windows.log"
mkdir -p build
: > "$LOG"
fail() { echo "build_windows.sh: $*" | tee -a "$LOG" >&2; exit 1; }

LLVMNAME=llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64
LLVMSHA=e7a15a49a2ea95e9f3d8a9d0cfabe5052a4b10fb4777cc54de5a8c27b64bb701
LLVM="$C/.tools/$LLVMNAME"
[ "$(uname -m)" = "x86_64" ] || fail "needs an x86_64 Linux PC (llvm-mingw's Linux build is x86_64)"

echo "[1/5] Checking tools (llvm-mingw for Windows, cmake, ninja, git, python3)"
if [ ! -x "$LLVM/bin/x86_64-w64-mingw32-clang++" ]; then
  echo "  downloading llvm-mingw 20261117 (85 MB, once) ..."
  mkdir -p .tools
  curl -L --fail --retry 3 -o ".tools/$LLVMNAME.tar.xz" \
    "https://github.com/mstorsjo/llvm-mingw/releases/download/20261117/$LLVMNAME.tar.xz" >> "$LOG" 2>&1 ||
    fail "download of llvm-mingw failed (internet connection?)"
  echo "$LLVMSHA  .tools/$LLVMNAME.tar.xz" | sha256sum -c --quiet - >> "$LOG" 2>&1 ||
    fail "llvm-mingw download has the wrong sha256 (kept as .tools/$LLVMNAME.tar.xz)"
  tar -xJf ".tools/$LLVMNAME.tar.xz" -C .tools || fail "could not unpack llvm-mingw"
  mv ".tools/$LLVMNAME.tar.xz" ".tools/$LLVMNAME.tar.xz.done"
fi
# cmake / ninja: the system's, else the ones build.sh downloaded into .tools
for d in .tools/cmake-*/bin .tools/ninja-*; do [ -d "$d" ] && PATH="$PATH:$C/$d"; done
export PATH="$LLVM/bin:$PATH"
for t in cmake ninja git python3 x86_64-w64-mingw32-clang++; do
  command -v "$t" >/dev/null 2>&1 || fail "$t not found"
done
PY=$(command -v python3)
x86_64-w64-mingw32-clang++ --version >> "$LOG" 2>&1
cmake --version >> "$LOG" 2>&1

# the same runtime and librw as build.sh (shared .tools/runtime and .tools/librw)
P=.tools/runtime
[ -f runtime/BASE_VERSION.txt ] || fail "runtime/ is missing"
if [ ! -f .tools/librw/rw.h ]; then
  echo "  fetching librw 18532c2 with git ..."
  rm -rf .tools/librw.tmp && git init -q .tools/librw.tmp &&
    git -C .tools/librw.tmp fetch -q --depth 1 https://github.com/aap/librw 18532c2e13efbc1aa43f0b00b4459831f9414de0 >> "$LOG" 2>&1 &&
    git -C .tools/librw.tmp -c advice.detachedHead=false checkout -q FETCH_HEAD >> "$LOG" 2>&1 &&
    [ -f .tools/librw.tmp/rw.h ] || fail "could not fetch librw (git, internet connection?)"
  rm -rf .tools/librw; mv .tools/librw.tmp .tools/librw
fi
echo "[2/5] Preparing the runtime (base + ports)"
GC=${GIT_CONFIG_COUNT:-0}
env GIT_CONFIG_COUNT=$((GC + 1)) "GIT_CONFIG_KEY_$GC=core.autocrlf" "GIT_CONFIG_VALUE_$GC=true" \
  "$PY" tools/prepare.py runtime "$P" >> "$LOG" 2>&1 || fail "preparing the runtime failed (see $LOG)"
"$PY" tools/prepare.py fixtimes decomp base tools >> "$LOG" 2>&1 || true
"$PY" tools/decomp_unity_scan.py decomp >> "$LOG" 2>&1 || true

# cross-compile settings: Windows target, llvm-mingw's compilers and resource compiler
OUT=.tools/out-win-sho
GAMEDIR="$C/build/pc-windows"
mkdir -p "$OUT" "$GAMEDIR"
TC="$C/$OUT/llvm-mingw-toolchain.cmake"
cat > "$TC" <<EOF
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_C_COMPILER "$LLVM/bin/x86_64-w64-mingw32-clang")
set(CMAKE_CXX_COMPILER "$LLVM/bin/x86_64-w64-mingw32-clang++")
set(CMAKE_RC_COMPILER "$LLVM/bin/x86_64-w64-mingw32-windres")
set(CMAKE_FIND_ROOT_PATH "$LLVM/x86_64-w64-mingw32")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
EOF
# source paths in the exes start at "." (no folder or user name inside them), as build.bat / build.sh
PREFIXMAP=; [[ "$C" == *" "* ]] || PREFIXMAP=" -ffile-prefix-map=$C=."
DEBUGTOOLS=OFF; [ "${DEBUG_TOOLS:-0}" = "1" ] && DEBUGTOOLS=ON
echo "[3/5] Configuring (cmake, Windows target; debug tools $DEBUGTOOLS)"
# PS2X_RUNNER_MEMGATE=OFF: the memory gate is a Windows program put in front of each compile; it can't run here
cmake -S "$P" -B "$OUT" -G Ninja -DCMAKE_TOOLCHAIN_FILE="$TC" -DCMAKE_BUILD_TYPE=RelWithDebInfo \
  "-DCMAKE_CXX_FLAGS_RELWITHDEBINFO=-O2 -DNDEBUG$PREFIXMAP" "-DCMAKE_C_FLAGS_RELWITHDEBINFO=-O2 -DNDEBUG$PREFIXMAP" \
  -DPS2X_DECOMP_DIR="$C/decomp" -DPS2X_LIBRW_DIR="$C/.tools/librw" -DPS2X_GAME_DIR="$GAMEDIR" \
  -DPS2X_ENABLE_AGRESSIVE_LOGS=OFF -DPS2X_RUNNER_UNITY_BUILD_BATCH_SIZE=8 -DPS2X_DECOMP_PCH=ON -DPS2X_DECOMP_UNITY=ON \
  -DPS2X_NO_RECOMPILED=ON -DPS2X_DEBUG_TOOLS=$DEBUGTOOLS -DPS2X_SHOW_WINDOWS_CONSOLE=OFF -DPS2X_TRACY=OFF \
  -DPS2X_RUNNER_MEMGATE=OFF -DPython3_EXECUTABLE="$PY" >> "$LOG" 2>&1 || fail "cmake failed (see $LOG)"
echo "[4/5] Building sho.exe, launcher.exe, psp_tool.exe (log: $LOG)"
ninja -C "$OUT" sho_game sho_launcher psp_tool sdl3_check >> "$LOG" 2>&1 || fail "the build failed (see $LOG)"

# the game folder: exes + the fonts / buttons CMake copies
find_exe() { find "$OUT" -name "$1" -type f | head -n 1; }
cp -f "$(find_exe sho_game.exe)" "$GAMEDIR/sho.exe"
cp -f "$(find_exe launcher.exe)" "$GAMEDIR/launcher.exe"
cp -f "$(find_exe sdl3_check.exe)" "$GAMEDIR/sdl3_check.exe"
mkdir -p "$GAMEDIR/tools"; cp -f "$(find_exe psp_tool.exe)" "$GAMEDIR/tools/psp_tool.exe"
# the launcher's Import PSP Files and Play check scripts beside psp_tool.exe, with Windows line ends (as build.bat, port 7920)
for s in import_psp psp_check; do
  [ -f "$P/core/src/launcher/tools/$s.bat" ] && "$PY" -c "import sys; d = open(sys.argv[1], 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'); open(sys.argv[2], 'wb').write(d)" "$P/core/src/launcher/tools/$s.bat" "$GAMEDIR/tools/$s.bat"
done
G=$(find "$OUT" -type d -path '*/gamedata/hd_fonts' | head -n 1)
[ -d "$GAMEDIR/gamedata/hd_fonts" ] || { [ -n "$G" ] && mkdir -p "$GAMEDIR/gamedata" && cp -r "$G" "$GAMEDIR/gamedata/"; }
if [ "$DEBUGTOOLS" = "ON" ]; then
  D=$(find_exe sho_debug.dll); [ -n "$D" ] && mkdir -p "$GAMEDIR/debug" && cp -f "$D" "$GAMEDIR/debug/"
fi
# each exe may only need Windows' own DLLs (no DLL beside the game); list what each one imports, in the log
for e in sho.exe launcher.exe tools/psp_tool.exe; do
  echo "$e imports: $(x86_64-w64-mingw32-objdump -p "$GAMEDIR/$e" | sed -n 's/.*DLL Name: //p' | tr '\n' ' ')" >> "$LOG"
done
ls "$GAMEDIR"/*.dll >/dev/null 2>&1 && echo "  warning: DLLs beside the game in $GAMEDIR" | tee -a "$LOG"
echo "BUILD_FINISHED" >> "$LOG"

if [ "${NOZIP:-0}" = "1" ]; then echo "done: $GAMEDIR"; exit 0; fi
echo "[5/5] Making build/release-windows/SHO_Native_Port_Windows.zip"
mkdir -p build/release-windows
ZIP="$C/build/release-windows/SHO_Native_Port_Windows.zip"
[ -e "$ZIP" ] && mv "$ZIP" "$ZIP.old-$(date +%Y%m%d-%H%M%S)"
"$PY" - "$GAMEDIR" "$ZIP" <<'EOF'
import os, sys, zipfile
src, out = sys.argv[1], sys.argv[2]
skip_dirs = {"logs", "saves", "updates", "model_cache", "autotest", "iso", "shader_cache"}
if os.environ.get("DEBUG_TOOLS", "0") != "1":
    skip_dirs.add("debug")
n = 0
with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for root, dirs, files in os.walk(src):
        rel = os.path.relpath(root, src)
        if rel == ".":
            dirs[:] = [d for d in dirs if d not in skip_dirs]
        dirs.sort()
        for f in sorted(files):
            if rel == "." and (f.endswith((".ini", ".log", ".txt")) or f.startswith("update_note")):
                continue
            p = os.path.join(root, f)
            z.write(p, os.path.relpath(p, src).replace(os.sep, "/"))
            n += 1
print(f"{n} files")
EOF
sha256sum "$ZIP" | tee -a "$LOG"
echo "done: $ZIP"
