#!/bin/bash
# port 3802: packs the Linux build (build/pc from build.sh) into one file: build/Silent_Hill_Origins-x86_64.AppImage.
#   bash build.sh          builds the game and the launcher (once, or after a change)
#   bash make_appimage.sh  then packs them. Log: build/appimage_console.log
#   Each step shows on screen as "[N/4] name", the same as build.sh; the full output goes to the log.
#
#   Nothing needs installing with the package manager: the first run downloads appimagetool 1.9.1 into .tools (15 MB,
#   once, checked against its SHA-256). The AppImage runtime is the one inside that appimagetool, so nothing else is
#   downloaded while packing. Still needed: bash, curl or wget.
#
# Running the AppImage (double-click it, or ./Silent_Hill_Origins-x86_64.AppImage):
#   - The AppImage itself can't be written to, so the first start (and the first start of a newer AppImage) copies
#     the game into its own folder, ~/.local/share/silent-hill-origins (SHO_HOME=<folder> for another one). The
#     settings (sho_pc.ini), saves, logs and F9 captures stay there too; a newer AppImage never touches them.
#   - The disc: chosen in the launcher's Disc tab, or "Silent Hill Origins.iso" in that folder's gamedata/, or an
#     .iso next to the AppImage (linked into gamedata/ when gamedata/ has none).
#   - Port 3801: a small window asks "Launcher or Play?" first. "Don't ask again" keeps the choice; the launcher's
#     Game tab (WHEN THE APP STARTS: ASK / LAUNCHER / PLAY) changes it back.
#     ./Silent_Hill_Origins-x86_64.AppImage --launcher   straight to the launcher
#     ./Silent_Hill_Origins-x86_64.AppImage --play       straight into the game
#     The menu entry has the same two as right-click actions (Open the Launcher, Play).
C=$(cd "$(dirname "$0")" && pwd); cd "$C" || exit 1
mkdir -p build
LOG=build/appimage_console.log
echo "sho-origins-native AppImage started $(date)" > "$LOG"
fail() { echo "$*"; echo "$*" >> "$LOG"; echo "AppImage FAILED: see $LOG"; exit 1; }

OUTFILE=build/Silent_Hill_Origins-x86_64.AppImage
APPDIR=build/AppDir
TOOL=.tools/appimagetool-1.9.1/appimagetool-x86_64.AppImage
TOOL_URL=https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage
TOOL_SHA=ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0
TOOL_RUNTIME_BYTES=944632 # the runtime at the start of that appimagetool (its ELF part: section headers end there)

# ---------------------------------------------------------------------------------------------------------------
echo "[1/4] Checking the build (build/pc: sho and the launcher)"
echo "=== [1/4] the build" >> "$LOG"
[ "$(uname -s)" = "Linux" ] || fail "make_appimage.sh runs on Linux (build.bat makes the Windows game)"
[ "$(uname -m)" = "x86_64" ] || fail "only x86-64 Linux is supported (this is $(uname -m))"
[ -x build/pc/sho ] || fail "build/pc/sho isn't there: run bash build.sh first"
# the launcher (port 3000): copied into build/pc by its CMake step; else the newest one in the build folders
LAUNCHER=build/pc/launcher
if [ ! -x "$LAUNCHER" ]; then
  # (port 6504: the build folders are .tools/out-zig-sho / .tools/out-sho since port 5559; the old ones last)
  LAUNCHER=$(find .tools/out-zig-sho .tools/out-sho .tools/out-zig .tools/out -name launcher -type f -perm -u+x 2>/dev/null | head -1)
  [ -n "$LAUNCHER" ] || fail "the launcher isn't built (no build/pc/launcher): run bash build.sh again"
fi
echo "  game:     build/pc/sho ($(du -h build/pc/sho | cut -f1))"
echo "  launcher: $LAUNCHER"
echo "game build/pc/sho, launcher $LAUNCHER" >> "$LOG"

# ---------------------------------------------------------------------------------------------------------------
echo "[2/4] Getting appimagetool (downloaded into .tools on the first run)"
echo "=== [2/4] appimagetool" >> "$LOG"
if [ ! -f "$TOOL" ]; then
  echo "  downloading appimagetool 1.9.1 (15 MB) ..."
  echo "downloading $TOOL_URL" >> "$LOG"
  mkdir -p "$(dirname "$TOOL")"
  if command -v curl >/dev/null 2>&1; then
    curl -sS -L --fail --retry 3 -o "$TOOL.part" "$TOOL_URL" >> "$LOG" 2>&1 || fail "download failed: $TOOL_URL (internet connection?)"
  elif command -v wget >/dev/null 2>&1; then
    wget -nv -O "$TOOL.part" "$TOOL_URL" >> "$LOG" 2>&1 || fail "download failed: $TOOL_URL (internet connection?)"
  else
    fail "curl or wget is needed for the download into .tools"
  fi
  if command -v sha256sum >/dev/null 2>&1; then sum=$(sha256sum "$TOOL.part"); else sum=$(shasum -a 256 "$TOOL.part"); fi
  [ "${sum%% *}" = "$TOOL_SHA" ] || { rm -f "$TOOL.part"; fail "appimagetool: SHA-256 is not the expected one, download deleted (try again)"; }
  mv -f "$TOOL.part" "$TOOL"
fi
chmod +x "$TOOL"
RUNTIME="$(dirname "$TOOL")/runtime-x86_64"
[ -s "$RUNTIME" ] || head -c "$TOOL_RUNTIME_BYTES" "$TOOL" > "$RUNTIME" || fail "could not take the runtime out of $TOOL"
echo "  appimagetool 1.9.1 ready"

# ---------------------------------------------------------------------------------------------------------------
echo "[3/4] Filling the AppDir (the game, the start script, the menu entry, the icon)"
echo "=== [3/4] AppDir: $APPDIR" >> "$LOG"
rm -rf "$APPDIR"
PAY="$APPDIR/usr/share/silent-hill-origins"
mkdir -p "$PAY" "$APPDIR/usr/share/applications" "$APPDIR/usr/share/icons/hicolor/256x256/apps"
# build/pc as it is, without what belongs to the player who built it (settings, saves, logs, discs) or to Windows
# (port 11101: nor a libsho_debug.so left beside sho by builds before 6507; the game loads debug/libsho_debug.so)
# (port 6510, 12-27: nor what the game made on the builder's own machine and makes again by itself on the player's:
# model_cache/ (models converted from the builder's disc, ~400 MB), shadow_cache/, vk_pipelines*.bin (Vulkan pipelines
# for the builder's GPU and driver), screenshots, crash dumps (*.dmp), and an old data/hd_fonts from before port 2806)
tar -C build/pc \
  --exclude='./sho_pc.ini' --exclude='./sho_pc.ini.*' --exclude='./start_choice.txt' --exclude='./imgui.ini' \
  --exclude='./logs' --exclude='./gamedata' --exclude='./mc0' --exclude='./mc1' --exclude='./saves' --exclude='*.sav' \
  --exclude='*.iso' --exclude='*.ISO' --exclude='*.exe' --exclude='*.dll' --exclude='*.bat' --exclude='*.pdb' \
  --exclude='./appimage_build*.txt' --exclude='./libsho_debug.so' \
  --exclude='./model_cache' --exclude='./shadow_cache' --exclude='./vk_pipelines*.bin' --exclude='./screenshots' \
  --exclude='./screenshot*' --exclude='*.dmp' --exclude='./data/hd_fonts' --exclude='./autotest' --exclude='./debug' -cf - . | tar -C "$PAY" -xf - || fail "could not copy build/pc into $PAY"
[ -x "$PAY/launcher" ] || cp -f "$LAUNCHER" "$PAY/launcher" || fail "could not copy the launcher"
# port 6508 (12-20, requested: "it is using the old button icons"): gamedata/ is left out above (the player's disc, saves
# and imported PSP files), but since port 2806 the game's own HD pictures live in gamedata/hd_fonts (button icons,
# new letters, controls pictures, main menu words), which the build puts there. They go in; without them the game
# drew its original buttons and letters
if [ -d build/pc/gamedata/hd_fonts ]; then
  mkdir -p "$PAY/gamedata" && cp -Rf build/pc/gamedata/hd_fonts "$PAY/gamedata/" || fail "could not copy gamedata/hd_fonts"
else
  echo "  warning: build/pc/gamedata/hd_fonts is missing: the AppImage gets the game's original buttons and letters"
fi
# what this AppImage holds: a new one is copied into the player's folder once (AppRun compares this file)
{ echo "made $(date -u '+%Y-%m-%d %H:%M:%S UTC')"; (cd "$PAY" && sha256sum sho launcher 2>/dev/null); } > "$PAY/appimage_build.txt"
echo "  $(find "$PAY" -type f | wc -l) files, $(du -sh "$PAY" | cut -f1)"
find "$PAY" -type f | sed "s|^$PAY/|  |" >> "$LOG"

cat > "$APPDIR/AppRun" <<'EOF'
#!/bin/sh
# port 3802: Silent Hill Origins, the Linux app (make_appimage.sh). The AppImage can't be written to, so its game
# files are copied once (and again for each newer AppImage) into the game's own folder, which also holds the
# settings, saves and logs: ~/.local/share/silent-hill-origins (SHO_HOME=<folder> for another one). The game and
# the launcher run from there. Then the launcher starts with --ask (port 3801): "Launcher or Play?", unless WHEN THE
# APP STARTS says LAUNCHER or PLAY.   --launcher: straight to the launcher   --play: straight into the game
HERE="$(dirname "$(readlink -f "$0")")"
PAY="$HERE/usr/share/silent-hill-origins"
DATA="${SHO_HOME:-${XDG_DATA_HOME:-$HOME/.local/share}/silent-hill-origins}"
say() { echo "Silent Hill Origins: $*" >&2; }
mkdir -p "$DATA/gamedata" "$DATA/logs" || { say "can't make the folder $DATA"; exit 1; }
# the game files, when this AppImage's aren't there yet. appimage_build_copied.txt is written after the copy, so a
# copy cut short (disk full, closed) is done again at the next start
if ! cmp -s "$PAY/appimage_build.txt" "$DATA/appimage_build_copied.txt"; then
  say "copying the game into $DATA ..."
  rm -f "$DATA/appimage_build_copied.txt"
  # port 11101 (12-20, requested: the AppImage "is using old things and also has bugs that aren't present in the normal
  # linux build"): the copy only ever added and overwrote, so files from every older AppImage stayed in this folder
  # (an old data/hd_fonts the game still read, old tools, caches made by older code). Now everything that isn't the
  # player's own is first MOVED (nothing deleted) to old_program/<time>/, so the folder holds exactly this AppImage's
  # game plus the player's settings, saves, logs, PSP files and discs. old_program/ can be deleted by hand.
  OLD="$DATA/old_program/$(date +%Y%m%d_%H%M%S)"
  for f in "$DATA"/* "$DATA"/.[!.]*; do
    [ -e "$f" ] || [ -L "$f" ] || continue
    case "$(basename "$f")" in
      sho_pc.ini|sho_pc.ini.*|controls.ini|decomp.ini|start_choice.txt|imgui.ini|test_7618.txt|icons) continue ;;
      logs|saves|mc0|mc1|replays|old_program|gamedata|*.sav|*.iso|*.ISO) continue ;;
    esac
    mkdir -p "$OLD" && mv -f "$f" "$OLD/" || { say "couldn't move the old $(basename "$f") aside"; exit 1; }
  done
  # in gamedata/ only the game's own pictures are program files; discs, saves and PSP files stay
  if [ -e "$DATA/gamedata/hd_fonts" ]; then
    mkdir -p "$OLD/gamedata" && mv -f "$DATA/gamedata/hd_fonts" "$OLD/gamedata/" || { say "couldn't move the old gamedata/hd_fonts aside"; exit 1; }
  fi
  [ -d "$OLD" ] && say "the older game files were moved to $OLD (safe to delete)"
  cp -Rf "$PAY/." "$DATA/" || { say "couldn't copy the game into $DATA (disk full?)"; exit 1; }
  cp -f "$PAY/appimage_build.txt" "$DATA/appimage_build_copied.txt"
fi
# a disc image next to the AppImage, linked into gamedata/ when gamedata/ has none (links to a moved disc go)
HAVE_ISO=
for f in "$DATA/gamedata/"*.iso "$DATA/gamedata/"*.ISO; do
  [ -L "$f" ] && [ ! -e "$f" ] && rm -f "$f"
  [ -f "$f" ] && HAVE_ISO=1
done
if [ -n "${APPIMAGE:-}" ] && [ -z "$HAVE_ISO" ]; then
  for f in "$(dirname "$APPIMAGE")"/*.iso "$(dirname "$APPIMAGE")"/*.ISO; do
    [ -f "$f" ] && ln -s "$f" "$DATA/gamedata/$(basename "$f")"
  done
fi
export PS2X_HOME="$DATA"
export LD_LIBRARY_PATH="$DATA${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
cd "$DATA" || exit 1
[ -x "$DATA/launcher" ] && exec "$DATA/launcher" --ask "$@"
exec "$DATA/sho"
EOF
chmod +x "$APPDIR/AppRun"

cat > "$APPDIR/silent-hill-origins.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=Silent Hill Origins
Comment=Silent Hill: Origins, recompiled for PC
Exec=silent-hill-origins
Icon=silent-hill-origins
Terminal=false
Categories=Game;
Actions=Launcher;Play;

[Desktop Action Launcher]
Name=Open the Launcher
Exec=silent-hill-origins --launcher

[Desktop Action Play]
Name=Play
Exec=silent-hill-origins --play
EOF
cp -f "$APPDIR/silent-hill-origins.desktop" "$APPDIR/usr/share/applications/"

# the icon: the game's own (port 3041's sho.ico, the Jocasta artifact, when this build made it), else our own
# placeholder (port 14900), else a plain one
ICON="$APPDIR/silent-hill-origins.png"
ICO=$(find build .tools/out-zig-sho .tools/out-sho .tools/out-zig .tools/out -path '*sho_icons/sho.ico' -type f 2>/dev/null | head -1)
# port 14900 (12-27, requested: "it's just a square"): sho_icons/ is only made with -DPS2X_DISC_ICONS=ON (off since 7401),
# so every AppImage got the plain square below. Now our own placeholder icon (port 7402's res/sho_placeholder.ico, the
# red 0: nothing from the game, the same one the Windows sho.exe carries) comes before the square.
if [ -z "$ICO" ]; then
  for f in .tools/runtime/core/res/sho_placeholder.ico runtime/core/res/sho_placeholder.ico; do
    [ -f "$f" ] && { ICO="$f"; break; }
  done
fi
PY=$(ls .tools/python-*/bin/python3 2>/dev/null | head -1); [ -n "$PY" ] || PY=$(command -v python3)
if [ -n "$ICO" ] && [ -n "$PY" ]; then
  # the largest PNG inside the .ico
  "$PY" -I -c '
import struct, sys
d = open(sys.argv[1], "rb").read()
n = struct.unpack_from("<H", d, 4)[0]
best = None
for i in range(n):
    w, h, _, _, _, _, size, off = struct.unpack_from("<BBBBHHII", d, 6 + 16 * i)
    w = w or 256
    if d[off:off + 8] == b"\x89PNG\r\n\x1a\n" and (best is None or w > best[0]):
        best = (w, d[off:off + size])
if best is None:
    sys.exit(1)
open(sys.argv[2], "wb").write(best[1])
' "$ICO" "$ICON" >> "$LOG" 2>&1 && echo "  icon: $ICO"
fi
if [ ! -s "$ICON" ]; then
  base64 -d > "$ICON" <<'EOF'
iVBORw0KGgoAAAANSUhEUgAAAQAAAAEACAYAAABccqhmAAADVklEQVR42u3aoRHAIBBFQTRDAVFoqqN/B00EArkV2wB/7ilSK3kAMSWPAAIACAAgAIAAAAIACAAgAIAAAAIACAAgAIAAAAIACAAgAIAAAD8MQK8PsIkAgAAIAAiAAIAACAAIgACAAAgACIAAgAB8HQCfLuC8exIAEAABAAEQABAAAQABEAAQAAEAARAAEAABAAEQABAAAQABEAAQAAEAARAAEAABAAEQABAAo4IAAAIACAAgAIAAAAIACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAAGBUEABAAQAAAAQAEABAAEAABAAEQABAAAQABEAAQAAEAARAAEAABAAEQABAAAQABEAAQAAEAARAAEAABAAEQABAAAQABEAAQAAEAARAAEAABAAEQABAAAQABEAAQAAEAARAAEAABAAEQABAAAQABEAAQAAEAARAAEACjggAAAgAIACAAgAAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACAAgAIACAAAACAAgAIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAIAAAAIACAAgAIAAAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAiAAIAACAAIgACAAAgACIAAgAAIAAgAIACAAQJQAAO8RABAAAQABEAAQAAEAARAAEAABAAEQABCA1QEA7iMAIACAAAACAAgAIACAAAACAAgAIACAAAACAAgAIACAAAACAAgAcJAJna2iKtAnW3wAAAAASUVORK5CYII=
EOF
  echo "  icon: a plain one (no sho_icons/sho.ico in this build)"
fi
cp -f "$ICON" "$APPDIR/usr/share/icons/hicolor/256x256/apps/silent-hill-origins.png"
cp -f "$ICON" "$APPDIR/.DirIcon"

# ---------------------------------------------------------------------------------------------------------------
echo "[4/4] Packing (appimagetool, about a minute)"
echo "=== [4/4] appimagetool" >> "$LOG"
rm -f "$OUTFILE"
# APPIMAGE_EXTRACT_AND_RUN: appimagetool runs without FUSE; --runtime-file: no download while packing
APPIMAGE_EXTRACT_AND_RUN=1 ARCH=x86_64 "$TOOL" --no-appstream --runtime-file "$RUNTIME" "$APPDIR" "$OUTFILE" >> "$LOG" 2>&1 \
  || fail "appimagetool failed: see $LOG"
chmod +x "$OUTFILE"
echo "APPIMAGE_FINISHED" >> "$LOG"
echo "AppImage finished: $OUTFILE ($(du -h "$OUTFILE" | cut -f1))"
