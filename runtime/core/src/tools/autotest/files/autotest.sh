#!/usr/bin/env bash
# port 11024 (12-23: "can you make autotest sh files for linux as well?"): autotest.bat for Linux. AUTOMATIC
# TEST RUN: start it and walk away. For each spot in a list the game starts, New Game goes to that spot (LEVEL
# SELECT), waits there, saves a picture and its log, and quits. Then the pictures are compared and the logs scanned.
#
#   bash autotest.sh [list] [renderer] [gs | psp]
#     list      spots_quick.txt (default, ~45 min), rooms_all.txt (every room, ~4 h), spots_menus.txt, or your own;
#               retest: what the last run of this renderer flagged + spots_retest.txt
#     renderer  opengl, vulkan, or ini (default: whatever sho_pc.ini says). sho_pc.ini is backed up first and put
#               back at the end (autotest/sho_pc.ini.before_autotest if the run was stopped half way).
#     gs        OpenGL against the PS2's own GS picture of the same frame. Slower. Forces opengl.
#     psp       the run in GRAPHICS MODE PSP (every PSP switch on, as the launcher's PSP mode); needs Import PSP
#               Files done once. Its own folders: runs/NNN_psp-<renderer>, good/psp-<renderer>.
#
# Works in the build folder (build/pc/autotest) and in the AppImage's game folder
# (~/.local/share/silent-hill-origins/autotest): the game folder is the one above this script.
# Results: autotest/runs/NNN_<kind>/ (pictures, logs, compare.html, compare.txt, scan.txt).
# Needs the debug tools (debug/libsho_debug.so and debug/sho_autotest: a normal build has them).
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GAME="$(cd "$AT/.." && pwd)"
lower() { printf '%s' "$1" | tr '[:upper:]' '[:lower:]'; }
LIST="${1:-spots_quick.txt}"
[ ! -e "$LIST" ] && [ -e "$AT/$LIST" ] && LIST="$AT/$LIST"
API="$(lower "${2:-ini}")"
GS="$(lower "${3:-}")"
[ "$API" = gs ] && { GS=gs; API=opengl; }
[ "$GS" = gs ] && API=opengl
MODE=
[ "$GS" = psp ] && { MODE=psp; GS=; }
# port 12604: pspgeo = PSP with psp_geometry=1, psp_rooms=0 (the PSP GEOMETRY props check)
GEO=
[ "$GS" = pspgeo ] && { MODE=psp; GEO=1; GS=; }
INI="$GAME/sho_pc.ini"
if [ "$API" = ini ]; then
  API=opengl
  if [ -f "$INI" ]; then
    v="$(tr -d '\r' < "$INI" | grep -i '^graphics_api=' | tail -1 | cut -d= -f2-)"
    [ -n "$v" ] && API="$v"
  fi
fi
API="$(lower "$(printf '%s' "$API" | sed 's/[#[:space:]].*//')")"
[ "$API" = d3d12 ] && API=vulkan
case "$API" in
  d3d9) echo "autotest: DIRECTX 9 is Windows only"; exit 1 ;;
esac
KIND="$API"
[ -n "$MODE" ] && KIND="psp-$API"
[ -n "$GEO" ] && KIND="pspgeo-$API"
TOOL="$GAME/debug/sho_autotest"

retest() {
  # the newest runs/NNN_<kind> folder, scanned again with today's patterns into autotest/retest_from/
  LIST="$AT/retest_now.txt"
  local pat="$KIND" prev=""
  [ "$GS" = gs ] && pat="${KIND}_gs"
  prev="$(ls -1d "$AT"/runs/*_"$pat" 2>/dev/null | sort -r | head -1)"
  [ -x "$TOOL" ] || { echo "autotest: no debug/sho_autotest for the retest list"; LIST=; return; }
  mkdir -p "$AT/retest_from"
  rm -f "$AT/retest_from/retest.txt"
  [ -n "$prev" ] && [ -f "$prev/list.txt" ] && "$TOOL" scan "$prev/list.txt" "$prev" "$AT/log_patterns.txt" "$AT/retest_from" >/dev/null
  if [ -n "$prev" ]; then echo "Retest: the spots $prev had something to look at, plus spots_retest.txt"
  else echo "Retest: no earlier $pat run yet, so spots_retest.txt only"; fi
  "$TOOL" merge "$LIST" "$AT/retest_from/retest.txt" "$AT/spots_retest.txt"
  [ $? -eq 3 ] && { echo "Nothing to retest: the last $pat run had nothing to look at and spots_retest.txt is empty."; LIST=; }
}
[ "$(lower "$LIST")" = retest ] && { retest; [ -n "$LIST" ] || exit 0; }
SCRIPT="$AT/spot.txt"
case "$(lower "$LIST")" in *menus*) SCRIPT="$AT/spot_menus.txt" ;; esac

[ -x "$GAME/sho" ] || { echo "autotest: no sho in $GAME"; exit 1; }
[ -f "$GAME/debug/libsho_debug.so" ] || { echo "autotest: no debug/libsho_debug.so: the test switches need it"; exit 1; }
[ -f "$LIST" ] || { echo "autotest: no spot list $LIST"; exit 1; }
LIST="$(cd "$(dirname "$LIST")" && pwd)/$(basename "$LIST")"

# the run's folder: runs/001_<kind>, runs/002_<kind> ...
N=1
while :; do
  NN="$(printf '%03d' "$N")"
  if [ -e "$AT/runs/$NN" ] || ls -d "$AT/runs/${NN}_"* >/dev/null 2>&1; then N=$((N + 1)); else break; fi
done
OUT="$AT/runs/${NN}_$KIND"
[ "$GS" = gs ] && OUT="${OUT}_gs"
mkdir -p "$OUT"
tr -d '\r' < "$LIST" > "$OUT/list.txt"
{
  echo "list=$LIST"; echo "renderer=$API"; echo "gs=$GS"; echo "mode=$MODE"; echo "kind=$KIND"
  echo "sho_exe=$(date -r "$GAME/sho" '+%Y-%m-%d %H:%M') $(stat -c %s "$GAME/sho")"
} > "$OUT/run.txt"

# the renderer: sho_pc.ini's graphics_api line for the run (backed up, put back at the end). An unfinished run's
# backup is put back first
RESTORE=
BAK="$AT/sho_pc.ini.before_autotest"
if [ -f "$BAK" ] && [ -f "$INI" ]; then cp -f "$BAK" "$INI"; echo "autotest: the settings from before an unfinished test run were put back first"; fi
if [ -f "$INI" ]; then
  cp -f "$INI" "$BAK"
  RESTORE=1
  tr -d '\r' < "$BAK" | grep -viE '^(graphics_api|fps_limit)=' > "$INI"
  echo "graphics_api=$API" >> "$INI"
  echo "fps_limit=30" >> "$INI" # port 12602 (12-24: "Limit fps to 30 fps. So it's easier to run")
fi
put_back() { [ -n "$RESTORE" ] && [ -f "$BAK" ] && cp -f "$BAK" "$INI" && rm -f "$BAK"; RESTORE=; }
trap 'put_back; exit 130' INT TERM
if [ -n "$MODE" ]; then
  [ -n "$RESTORE" ] || { echo "autotest: no sho_pc.ini to set PSP mode in"; exit 1; }
  # the PSP mode lines (the launcher's GRAPHICS MODE PSP): the old lines of those settings out, the PSP ones in
  KEYS="psp_sounds ps2_fixes psp_geometry psp_lighting psp_effects psp_rooms psp_shadows psp_item_models psp_movies psp_character_models psp_skydomes psp_textures psp_travis_model psp_monster_models psp_character_animations"
  pat='^(graphics_api|fps_limit|flashlight|shadow_resolution|shadow_distance|ps2_softening|room_lighting'
  for k in $KEYS; do pat="$pat|$k"; done
  tr -d '\r' < "$BAK" | grep -viE "$pat)=" > "$INI"
  echo "graphics_api=$API" >> "$INI"
  echo "fps_limit=30" >> "$INI"
  for k in $KEYS; do if [ -n "$GEO" ] && [ "$k" = psp_rooms ]; then echo "psp_rooms=0" >> "$INI"; else echo "$k=1" >> "$INI"; fi; done
  printf 'flashlight=psp\nshadow_resolution=ps2\nshadow_distance=original\nps2_softening=off\nroom_lighting=psp\n' >> "$INI"
  # as the launcher's Play: tools/psp_check.sh makes the PSP data file when it is missing or out of date
  if [ -f "$GAME/tools/psp_check.sh" ]; then
    echo "Checking the PSP data file (tools/psp_check.sh) ..."
    bash "$GAME/tools/psp_check.sh" --quick
    rc=$?
    [ $rc -ne 0 ] && echo "autotest: psp_check.sh ended with $rc: PSP files may be missing (Import PSP Files in the launcher)"
    echo "psp_check=$rc" >> "$OUT/run.txt"
  else
    echo "autotest: no tools/psp_check.sh: the PSP data file isn't checked"
  fi
fi

echo
echo "AUTOMATIC TEST RUN $NN: $LIST, renderer $API $GS $MODE"
echo "Results go to $OUT"
echo "Don't touch the game window while it runs (the controller and keyboard are ignored anyway)."
echo

export PS2X_HOME="$GAME"
export LD_LIBRARY_PATH="$GAME${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export PS2X_RUN_SECONDS=600 PS2X_SHOT_DIR="$OUT" PS2X_GOD=1 PS2X_11004_ON=1
# port 12600: the frame recorder (each spot's logs/rec12600_*.txt go to <id>_rec12600_*.txt); PS2X_12600_OFF=1: off
[ -z "${PS2X_12600_OFF:-}" ] && export PS2X_12600_ON=1
# port 12607: movies that don't loop (the logos, story movies) end after 2 s; AUTOTEST_MOVIES=1: they play out
[ -z "${AUTOTEST_MOVIES:-}" ] && export PS2X_12607_FAST=1
if [ "$GS" = gs ]; then export PS2X_LIBRW_ALONE=0; else unset PS2X_LIBRW_ALONE; fi
cd "$GAME" || exit 1
while read -r ID SPOTSCRIPT _; do
  case "$ID" in ''|'#'*) continue ;; esac
  export PS2X_PAD_SCRIPT="$SCRIPT"
  case "$SPOTSCRIPT" in *.txt) [ -f "$AT/$SPOTSCRIPT" ] && export PS2X_PAD_SCRIPT="$AT/$SPOTSCRIPT" ;; esac
  echo "[$(date +%H:%M:%S)] $ID"
  export PS2X_LEVEL_SELECT="$ID" PS2X_SHOT_NAME="$ID" PS2X_SWEEP_OUT="$OUT/${ID}_result.txt"
  rm -f logs/sho_burst_01_00_librw.png logs/sho_burst_01_00_librw.txt logs/sho_burst_01_00_gs.png logs/rec12600_*.txt
  # port 12611: sho_autotest starts the game and closes it when it stalls (log stopped, no frame for 30 s, 3 minutes
  # over); the stall goes into the log and stalls.txt. AUTOTEST_NO_WATCH=1 or PS2X_12611_OFF=1: started straight
  if [ -z "${AUTOTEST_NO_WATCH:-}" ] && [ "${PS2X_12611_OFF:-}" != 1 ] && [ -x "$TOOL" ]; then
    "$TOOL" run "$GAME/logs/sho_run.log" "$PS2X_RUN_SECONDS" "$GAME/sho" < /dev/null
    [ $? -eq 3 ] && echo "$ID: stalled, the test closed the game (see $ID.log, last line)" >> "$OUT/stalls.txt"
  else
    "$GAME/sho" < /dev/null
  fi
  cp -f logs/sho_run.log "$OUT/$ID.log" 2>/dev/null
  [ -f logs/sho_burst_01_00_librw.png ] && mv -f logs/sho_burst_01_00_librw.png "$OUT/${ID}_librw.png"
  [ -f logs/sho_burst_01_00_gs.png ] && mv -f logs/sho_burst_01_00_gs.png "$OUT/${ID}_gs.png"
  for r in logs/rec12600_*.txt; do [ -f "$r" ] && mv -f "$r" "$OUT/${ID}_$(basename "$r")"; done
  [ -f "$OUT/$ID.png" ] || echo "    no picture taken (see scan.txt)"
done < "$OUT/list.txt"
put_back
trap - INT TERM

echo
echo "Checking the pictures and logs ..."
"$TOOL" scan "$OUT/list.txt" "$OUT" "$AT/log_patterns.txt" "$OUT"
# port 12601: the fix checks and the confirmed fixes' log lines
[ -f "$AT/fix_checks.txt" ] && "$TOOL" fixcheck "$OUT/list.txt" "$OUT" "$AT/fix_checks.txt" "$OUT"
[ -f "$AT/confirmed_fixes.txt" ] && "$TOOL" fixseed "$OUT/list.txt" "$OUT" "$AT/confirmed_fixes.txt" "$OUT/fix_seed.txt" >/dev/null
if [ "$GS" = gs ]; then
  "$TOOL" compare "$OUT/list.txt" "$OUT" "$OUT" "$OUT" gs
elif [ -d "$AT/good/$KIND" ]; then
  "$TOOL" compare "$OUT/list.txt" "$OUT" "$AT/good/$KIND" "$OUT"
else
  echo "No good run marked yet for $KIND: bash autotest_mark_good.sh $NN makes this run the reference."
fi
# a Vulkan run is also compared with the good OpenGL pictures (good/opengl, or good/psp-opengl for a PSP run)
GLREF=opengl
[ -n "$MODE" ] && GLREF=psp-opengl
if [ "$GS" != gs ] && [ "$API" != opengl ] && [ -d "$AT/good/$GLREF" ]; then
  mkdir -p "$OUT/vs_opengl"
  "$TOOL" compare "$OUT/list.txt" "$OUT" "$AT/good/$GLREF" "$OUT/vs_opengl"
fi
echo
echo "Done. Reports: $OUT/scan.txt and $OUT/compare.html"
if command -v xdg-open >/dev/null 2>&1; then
  [ -f "$OUT/compare.html" ] && xdg-open "$OUT/compare.html" >/dev/null 2>&1 &
  [ -f "$OUT/scan.txt" ] && xdg-open "$OUT/scan.txt" >/dev/null 2>&1 &
fi
exit 0
