#!/bin/sh
# port 11100: tools/psp_check.bat for Linux. The launcher's Play check from the game folder alone: psp_tool in this
#   tools folder makes the PSP data file (gamedata/psp/SH_psp_v2.pak) when it is missing or out of date, else it ends
#   at once.
#   tools/psp_check.sh               the same as tools/psp_check.sh --quick
#   tools/psp_check.sh --check       only says whether it is up to date (exit 3: it needs building)
#   Exit 9: psp_tool isn't here (run build.sh).
cd "$(dirname "$0")" || exit 9
if [ ! -x ./psp_tool ]; then
  echo "psp_tool isn't in $(pwd): run build.sh once first."
  exit 9
fi
PC=$(cd .. && pwd)
[ $# -eq 0 ] && set -- --quick
exec ./psp_tool --pc "$PC" "$@"
