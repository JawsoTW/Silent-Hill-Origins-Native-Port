/* port 12000 (12-23: "Have render distance also increase enemy spawn range, so we don't have enemy popups").
   Why enemies popped in: the town's enemy spawners (CRecyclerSpawner, CheckNearby_14B1E8, run each frame) measure
   from the room's own draw distance, the CZone far at +0x100 (23 outdoors). An enemy is made at its spawner when
   the player is between far + 2 and far + 8 from it (25..31), and taken away when the player is more than far + 8
   from the enemy. So on the PS2 an enemy always comes and goes just past the fog's end. RENDER DISTANCE (6700)
   pushes the camera's far out (x2 = 46, x3 = 69) but leaves the room's far as it is, so enemies were made and taken
   away at 25..31, in plain view.
   Now, while 6700 has the camera's far pushed out, CheckNearby_14B1E8 measures from the camera's far instead (the
   game's own +2 / +8 on top), so enemies still come and go just past the fog's end: X2 46 -> made at 48..54,
   X3 69 -> 71..77. ZONE draws the whole area, so no ring could be out of view there: it uses the X3 ring at most
   (a ring bigger than the area would never be reached and no enemy would ever be made). Everything else stays the
   game's: where they are made, how they walk and see, the game's limit of enemies alive at once, the one-spawn-a-
   frame rule. NORMAL and indoors: nothing changes. Plain C here; the hook is in ps2_runtime.cpp (next to 6700's).
   PS2X_12000_OFF=1: the game's 25..31 ring whatever the render distance. */
#ifndef PS2X_SPAWNREACH_12000_H
#define PS2X_SPAWNREACH_12000_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1 unless PS2X_12000_OFF=1 */
int ps2xSpawnReach12000On(void);
/* the far the spawner check should measure from: zoneFar (the room's own) unless cameraIsOurs (6700 set the
   camera's far) and cameraFar is beyond it; then cameraFar, at most zoneFar * 3 */
float ps2xSpawnReach12000Far(float zoneFar, float cameraFar, int cameraIsOurs);
/* one "[pc] port 12000" line when the far a spawner check uses changes (at most 40 lines) */
void ps2xSpawnReach12000Note(uint32_t spawner, uint32_t zone, float zoneFar, float useFar);
#ifdef __cplusplus
}
#endif
#endif
