#!/bin/sh
# port 11100: tools/import_psp.bat for Linux. Import PSP Files from the game folder alone (build/pc or the AppImage's
#   ~/.local/share/silent-hill-origins). Everything it uses is in this tools folder (psp_tool, put here by build.sh).
#   The launcher's Import PSP Files / Rebuild PSP Files / Choose PSP Copy... run it in a terminal window.
#   tools/import_psp.sh                  the PSP copy already known (psp_iso= in sho_pc.ini, or a PSP .iso in
#                                        gamedata or gamedata/psp)
#   tools/import_psp.sh <psp .iso>       that one; kept as psp_iso=
#   tools/import_psp.sh [...] --force    build everything again
#   No PSP copy found: it says so and ends with 4 (the launcher then opens its Open dialog for the .iso).
#   The full output goes to logs/psp_import.log. Everything goes to gamedata/psp/. Nothing on either disc image is changed.
cd "$(dirname "$0")" || exit 1
T=$(pwd)
PC=$(cd .. && pwd)
PT="$T/psp_tool"
mkdir -p "$PC/logs"
LOG="$PC/logs/psp_import.log"
echo "sho-origins-native PSP import started $(date)" > "$LOG"
wait_key() { [ "$NOPAUSE" = "1" ] && return; [ -t 0 ] || return; printf 'Press Enter to close. '; read -r _; }
fail() { echo "PSP import FAILED: see $LOG"; wait_key; exit 1; }
if [ ! -x "$PT" ]; then
  echo "psp_tool isn't in $T: run build.sh once first."
  fail
fi
echo "psp_tool: $PT" >> "$LOG"
echo "game folder: $PC" >> "$LOG"
PSP=
FORCE=
for a in "$@"; do
  case "$a" in
    --force) FORCE=--force ;;
    --pick) ;;
    *) PSP=$(realpath "$a" 2>/dev/null || echo "$a") ;;
  esac
done

echo "[1/5] Finding the PS2 disc and the PSP copy"
if [ -n "$PSP" ]; then "$PT" --pc "$PC" --find "$PSP" >> "$LOG" 2>&1; else "$PT" --pc "$PC" --find >> "$LOG" 2>&1; fi
RC=$?
grep '^\[import\] ' "$LOG"
if [ "$RC" = "4" ]; then
  echo "      No PSP copy found: run tools/import_psp.sh <your Silent Hill Origins PSP .iso>,"
  echo "      or use the launcher's Choose PSP Copy... button."
  echo "PSP import: no PSP copy found" >> "$LOG"
  [ "$SHO_LAUNCHER" = "1" ] || wait_key
  exit 4
fi
[ "$RC" = "2" ] && echo "      That file isn't the Silent Hill Origins PSP disc image: see $LOG"
[ "$RC" = "0" ] || fail

# psp_tool makes steps 2-5 itself, each shown as "[N/5] name  time", the rest in the log
"$PT" --pc "$PC" $FORCE --steps "$LOG" || fail
echo IMPORT_FINISHED >> "$LOG"
echo "PSP files imported: start the game with the launcher or sho (PC SETTINGS > PSP)."
[ "$SHO_LAUNCHER" = "1" ] || wait_key
exit 0
