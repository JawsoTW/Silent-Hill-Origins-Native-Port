#!/bin/sh
# port 13201: disc/disc_read_test.bat for Linux. Reads every file on the game disc in the DVD drive, times it, checks
#   each file against your .iso when the game has one, then 200 random reads in SH.ARC. List: logs/disc_read_test.txt
#   disc/disc_read_test.sh                   the first drive with the game disc in it (a full read: a few minutes)
#   disc/disc_read_test.sh /dev/sr0 --quick  that drive, SYSTEM.CNF + SLUS_217.31 + the first 64 MB of SH.ARC only
cd "$(dirname "$0")/.." || exit 9
if [ ! -x ./sho ]; then
  echo "sho isn't in $(pwd): run build.sh once first."
  exit 9
fi
./sho --disc-read-test "$@"
RC=$?
echo
case $RC in
  0) echo "Disc read test: all good." ;;
  1) echo "Disc read test: some reads failed or files differ. See logs/disc_read_test.txt" ;;
  *) echo "Disc read test: no disc could be read. See the line above." ;;
esac
exit $RC
