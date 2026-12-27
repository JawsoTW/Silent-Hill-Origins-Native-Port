#!/bin/sh
# port 13200: disc/use_disc_drive.bat for Linux. Play from the Silent Hill Origins (US) disc in the DVD drive.
#   disc/use_disc_drive.sh             the first drive with the game disc in it (kept as iso=drive in sho_pc.ini)
#   disc/use_disc_drive.sh /dev/sr0    that drive
# Your user needs read access to the drive (most desktops give it; else the optical or cdrom group).
cd "$(dirname "$0")/.." || exit 9
if [ ! -x ./sho ]; then
  echo "sho isn't in $(pwd): run build.sh once first."
  exit 9
fi
DRIVE=${1:-drive}
echo "Looking for the Silent Hill Origins disc in $DRIVE ..."
./sho --set-disc "$DRIVE"
RC=$?
if [ "$RC" -eq 0 ]; then
  echo "The game now plays from the disc drive. Start it as usual."
else
  echo "The disc drive wasn't used. The game keeps the disc it had."
fi
exit $RC
