/* port 12603 (12-24: "Do them all", the bug-finding tools: save and load the game state at a bug spot): A BUG
 * SPOT. A true snapshot of the whole game can't be taken yet (the game's threads run on their own native stacks until
 * the plain-C rewrite), so a spot is the room plus where Travis stands: his position, facing and health. Saved as one
 * text line,
 *     spot room=<room> pos X Y Z right X Y Z up X Y Z at X Y Z health H
 * by a test script's "savespot <name>" step (<shot name>_<name>_spot.txt beside the pictures), and at the top of every
 * frame recorder file (port 12600), so any slow frame's file is also a spot to go back to. A test script's
 * "loadspot <file>" step (or PS2X_SPOT=<file> at start) puts Travis back there once the camera is in that room (LEVEL
 * SELECT takes the test into the room first), and 2 s later the log says how far from the spot he is
 * ("[spot] port 12603"). Only with the debug tools (debug\sho_debug.dll). PS2X_12603_OFF=1: nothing.
 *
 * Plain C: the spot line, the requests from the test script (any thread) and the last spot seen (the game thread).
 * The game's memory is read and written by ps2_runtime.cpp's player hook (OnPlayerMessage_12E2A0, every frame). */
#ifndef PS2X_SPOT_12603_H
#define PS2X_SPOT_12603_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ps2xSpot12603
{
    char room[48];  /* the camera's room (port 6004's zone name, lower case) */
    float m[4][3];  /* Travis's frame: right, up, at (facing), position */
    float health;   /* +0xBDC (0 or less: not set back) */
    int valid;
} Ps2xSpot12603;

/* the spot as its text line (no newline); returns out */
char *ps2xSpotFormat12603(const Ps2xSpot12603 *s, char *out, int max);
/* the first "spot " line of text; 1: read */
int ps2xSpotParse12603(const char *text, Ps2xSpot12603 *s);
/* a file: written as one line / read from its first "spot " line (a recorder file works too); 1: done */
int ps2xSpotWrite12603(const char *path, const Ps2xSpot12603 *s);
int ps2xSpotRead12603(const char *path, Ps2xSpot12603 *s);

/* requests from the test script (any thread): save the spot now into path / go back to the spot in path */
void ps2xSpotAskSave12603(const char *path);
void ps2xSpotAskLoad12603(const char *path);
/* the player hook takes them (game thread): 1 and the path when there is one */
int ps2xSpotTakeSave12603(char *path, int max);
int ps2xSpotTakeLoad12603(char *path, int max);

/* the last spot the player hook saw (twice a second), for the frame recorder's files */
void ps2xSpotSetLast12603(const Ps2xSpot12603 *s);
int ps2xSpotGetLast12603(Ps2xSpot12603 *s);

#ifdef __cplusplus
}
#endif
#endif
