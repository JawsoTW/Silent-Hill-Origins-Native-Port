#!/bin/sh
# port 12602: THE RENDERER SPLIT CHECK on Linux (as autotest_split.bat): the same spots on OpenGL, then on Vulkan,
# then per spot <id>_split.png and <id>_drawdiff.txt in the Vulkan run's folder (summary split.txt).
#   ./autotest_split.sh [list]     list spots_split.txt (default)
AT="$(cd "$(dirname "$0")" && pwd)"
GAME="$(cd "$AT/.." && pwd)"
SL="${1:-spots_split.txt}"
[ -f "$SL" ] || SL="$AT/$SL"
[ -f "$SL" ] || { echo "autotest_split: no spot list $SL"; exit 1; }
TOOL="$GAME/debug/sho_autotest"
[ -x "$TOOL" ] || { echo "autotest_split: no debug/sho_autotest"; exit 1; }
export PS2X_12600_ON=1
"$AT/autotest.sh" "$SL" opengl
RA="$(ls -1d "$AT"/runs/*_opengl 2>/dev/null | sort | tail -1)"
"$AT/autotest.sh" "$SL" vulkan
RB="$(ls -1d "$AT"/runs/*_vulkan 2>/dev/null | sort | tail -1)"
[ -n "$RA" ] && [ -n "$RB" ] || { echo "autotest_split: a run folder is missing"; exit 1; }
echo "split check: A = $RA (opengl), B = $RB (vulkan)" > "$RB/split.txt"
tr -d '\r' < "$SL" | grep -v '^#' | awk 'NF{print $1}' | while read -r ID; do
  [ -f "$RA/$ID.png" ] && [ -f "$RB/$ID.png" ] && "$TOOL" split "$RA/$ID.png" "$RB/$ID.png" "$RB/${ID}_split.png" >/dev/null
  if [ -f "$RA/${ID}_draws.txt" ] && [ -f "$RB/${ID}_draws.txt" ]; then
    echo "$ID:" >> "$RB/split.txt"
    "$TOOL" drawdiff "$RA/${ID}_draws.txt" "$RB/${ID}_draws.txt" "$RB/${ID}_drawdiff.txt" >> "$RB/split.txt"
  else
    echo "$ID: no draw check on one of the two runs" >> "$RB/split.txt"
  fi
done
# port 12605: the split checks (fix_checks_split.txt) on the lined-up draw lists -> split_fixcheck.txt
[ -f "$AT/fix_checks_split.txt" ] && "$TOOL" fixcheck "$SL" "$RB" "$AT/fix_checks_split.txt" "$RB" split_fixcheck >> "$RB/split.txt"
echo "Done: $RB/split.txt"
