#!/bin/bash
# sho-origins-native: start the game on Linux, like play.bat (port 7400).
#   bash play.sh                       play. The first time (no disc kept yet, none in build/pc/gamedata) it asks for it
#   bash play.sh /path/to/game.iso     check it is Silent Hill Origins (US, SLUS_217.31), keep it, then play
#   bash play.sh pick                  choose another disc, then play
#   bash play.sh disc [FILE|pick]      only set, choose or check the disc; the game doesn't start (build.sh uses this)
# Asking uses zenity or kdialog when the desktop has one, else the path is typed in the terminal (Tab completes it, and
# a file dragged into the terminal works too). The disc is kept as iso= in build/pc/sho_pc.ini, where the game and the
# launcher read it. build/pc/sho --set-disc / --pick-disc / --find-disc do the checking, then quit.
abs() { [ -n "$1" ] && [ -e "$1" ] && echo "$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"; }
MODE=play
[ "$1" = disc ] && { MODE=disc; shift; }
ARG=$1; ARGABS=$(abs "$1")
cd "$(dirname "$0")" || exit 1
SHO=build/pc/sho
[ -x "$SHO" ] || { echo "build/pc/sho isn't built yet: run bash build.sh first."; exit 1; }

have_dialog() {
  { [ -n "$DISPLAY" ] || [ -n "$WAYLAND_DISPLAY" ]; } && { command -v zenity || command -v kdialog; } >/dev/null 2>&1
}
typed() {   # no dialog tool: ask in the terminal
  if [ ! -t 0 ]; then echo "No game disc: run  bash play.sh /path/to/your.iso"; return 1; fi
  local P
  while :; do
    read -r -e -p "Path to your Silent Hill Origins (US) .iso (Enter alone = cancel): " P || return 1
    P=${P%"${P##*[![:space:]]}"}                      # trailing spaces (a dragged-in file adds one)
    P=${P#\'}; P=${P%\'}; P=${P#\"}; P=${P%\"}; P=${P/#\~/$HOME}
    [ -z "$P" ] && return 1
    [ -f "$P" ] || { echo "  no such file: $P"; continue; }
    "$SHO" --set-disc "$(abs "$P")" && return 0      # when it's the wrong disc, sho says why
  done
}
pick() { if have_dialog; then "$SHO" --pick-disc; else typed; fi; }
find_disc() {   # the kept or gamedata disc, checked; asks only when there is none or it's the wrong one
  if have_dialog; then "$SHO" --find-disc; return; fi
  local OUT
  OUT=$("$SHO" --find-disc 2>/dev/null) && { echo "$OUT"; return 0; }
  typed
}

if [ "$ARG" = pick ]; then
  pick || echo "No disc chosen: the game keeps the one it had."
  find_disc
elif [ -n "$ARG" ]; then
  if [ -z "$ARGABS" ]; then echo "No such file: $ARG"; false
  else "$SHO" --set-disc "$ARGABS" || { echo "That isn't the Silent Hill Origins (US) disc, so the disc wasn't changed."; false; }
  fi || find_disc
else
  find_disc
fi
OK=$?
if [ $OK -ne 0 ]; then echo "No game disc chosen. Run  bash play.sh /path/to/your.iso"; exit 1; fi
[ $MODE = disc ] && exit 0
# port 7920: psp_tool is in build/pc/tools now
[ -x build/pc/tools/psp_tool ] && build/pc/tools/psp_tool --quick
exec "$SHO"
