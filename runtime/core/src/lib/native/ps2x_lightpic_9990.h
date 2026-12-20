/* port 9990: the torch light picture's depth drawn first (redo of 8157). Plain C. */
#ifndef PS2X_LIGHTPIC_9990_H
#define PS2X_LIGHTPIC_9990_H

#ifdef __cplusplus
extern "C" {
#endif

/* 1 = draw the dark copy's depth first (PS2X_9990_OFF=1: 0, as before). Asked once; prints its line once. */
int ps2xLightPic9990On(void);

/* One light picture drawn: passes = 2 with the depth drawn first, 1 without; meshes = the dark copy's meshes.
   Writes a "[librw] port 9990:" line now and then (counts only). */
void ps2xLightPic9990Note(int passes, unsigned meshes);

#ifdef __cplusplus
}
#endif

#endif
