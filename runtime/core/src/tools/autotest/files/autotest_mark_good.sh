#!/usr/bin/env bash
# port 11024: autotest_mark_good.bat for Linux. Make an automatic test run the reference ("good") for its kind:
#   bash autotest_mark_good.sh NNN      (the run's number in autotest/runs, e.g. 7 or 007; runs/007_vulkan works)
# Its pictures (and the ones a spot takes along the way, <id>_<name>.png) go to autotest/good/<kind>/; spots not in
# this run keep theirs.
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
[ -n "$1" ] || { echo "usage: bash autotest_mark_good.sh NNN"; exit 1; }
NN="$(printf '%03d' "$((10#$1))" 2>/dev/null)"
RUN="$AT/runs/$1"
[ -f "$RUN/run.txt" ] || RUN="$AT/runs/$NN"
[ -f "$RUN/run.txt" ] || RUN="$(ls -1d "$AT/runs/${NN}_"* 2>/dev/null | head -1)"
[ -n "$RUN" ] && [ -f "$RUN/run.txt" ] || { echo "autotest: no run $1 in $AT/runs"; exit 1; }
API="$(tr -d '\r' < "$RUN/run.txt" | grep -i '^renderer=' | tail -1 | cut -d= -f2-)"
K="$(tr -d '\r' < "$RUN/run.txt" | grep -i '^kind=' | tail -1 | cut -d= -f2-)"
[ -n "$K" ] && API="$K"
[ -n "$API" ] || exit 1
mkdir -p "$AT/good/$API"
COUNT=0
while read -r ID SCRIPT EXTRA; do
  case "$ID" in ''|'#'*) continue ;; esac
  case "$SCRIPT" in *.txt|'') ;; *) EXTRA="$SCRIPT $EXTRA" ;; esac
  for name in "$ID" $(for s in $EXTRA; do echo "${ID}_$s"; done); do
    [ -f "$RUN/$name.png" ] && cp -f "$RUN/$name.png" "$AT/good/$API/$name.png" && COUNT=$((COUNT + 1))
  done
done < <(tr -d '\r' < "$RUN/list.txt")
echo "Run $RUN's $COUNT pictures are now the good $API pictures ($AT/good/$API)."
