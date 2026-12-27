/* port 12309 (12-24, after half-size fog didn't pay off: "could just have less fog options like how the intro
   uses 500 and that could be a low setting"): FOG AMOUNT, how many of the game's drifting fog sheets are drawn.
     ORIGINAL  the disc's counts (town 1500, motel 1000, walkways 3000, lumberyard 2500, ...)
     MEDIUM    2/3 of them
     LOW       1/3 of them (the town's 1500 become 500, as many as the intro road has on the disc)
   Each sheet is made a little denser so the fog looks about as thick through the same distance (the alpha of one
   sheet: 1 - (1 - a)^(1 / share)); the box, size, colour and distances stay the game's. Fewer sheets = fewer
   see-through fog triangles to build and fill, the costliest single effect outdoors. The game's CFogConfig objects
   (list 0x338644) are changed in DrawAll_160468, the way port 10300 changes the intro road's: count and alpha set,
   the old point array handed back so ScatterPoints_15F4E0 lays out the new count. Off by default (ORIGINAL), never
   locked. PS2X_12309_OFF=1: never changed (the line still shows). Plain C. */
#ifndef PS2X_FOGAMOUNT_12309_H
#define PS2X_FOGAMOUNT_12309_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* FOG AMOUNT (ini fog_amount=original|medium|low): 0 ORIGINAL, 1 MEDIUM, 2 LOW */
int ps2xFogAmount12309Available(void);
int ps2xFogAmount12309Level(void);
void ps2xFogAmount12309SetLevel(int level);
int ps2xFogAmount12309Parse(const char *text);
const char *ps2xFogAmount12309IniName(int level);
const char *ps2xFogAmount12309MenuName(int level);
int ps2xFogAmount12309Off(void); /* PS2X_12309_OFF=1 */
/* in DrawAll_160468, before the game's: brings at most one fog object a call to the chosen amount. Returns the old
   point array to hand back to the game (OperatorDeleteArray 0x202350), or 0. skipIntro: leave the disc's intro road
   object (500 sheets, 15 m) for port 10300 to change first */
uint32_t ps2xFogAmount12309Step(uint8_t *rdram, int skipIntro);

#ifdef __cplusplus
}
#endif

#endif
