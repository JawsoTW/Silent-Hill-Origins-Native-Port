/* port 11720 (12-24: "for non-raytracing we could add screen space reflections"): REFLECTIONS, OFF / LOW /
   HIGH in PC SETTINGS > Graphics (OFF by default, never locked, never set by GRAPHICS MODE). Wet-look reflections on
   the level's floors and the ground: what is on the screen, seen in the floor, mostly when looked along it (Fresnel,
   as on Homecoming's Wet Reflections).

   The second pass of the scene effects base (port 11710), after AMBIENT OCCLUSION, before the see-through meshes,
   glows, the torch's beam and the 2D (so those are never in the floor, and never reflect twice). Only on:
     - the level's solid meshes (the lit shader marks them in the picture's alpha, port 11710's layout), never on
       characters, props or see-through meshes
     - surfaces facing up (the world's up as the camera holds it: the floor, the ground, flat level parts)
   It marches the reflected ray through the shared distance picture (the one depth, no extra buffer), takes the
   picture's colour where it meets something, and fades it out at the screen's edges, with distance along the ray,
   for surfaces facing away, and with the game's fog (fully fogged = none). LOW: half size, 16 steps; HIGH: full
   size, 32 steps and 4 to find the edge. Not on PS Vita / 3DS builds.
   PS2X_11720_OFF=1: never runs (the line still shows). PS2X_11720_DEBUG=1: the left half of the 3D shows where it
   reflects (white = strongest), the right half the reflection alone. Log lines "[librw] port 11720:". Plain C. */
#ifndef PS2X_SSR_11720_H
#define PS2X_SSR_11720_H

#ifdef __cplusplus
extern "C" {
#endif

/* the option: 0 OFF, 1 LOW, 2 HIGH (ini reflections=off|low|high) */
int ps2xSsr11720Level(void);
void ps2xSsr11720SetLevel(int level);
int ps2xSsr11720Parse(const char *text);
const char *ps2xSsr11720IniName(int level);
const char *ps2xSsr11720MenuName(int level);
/* 1 = this build and run may draw it (0 on PS Vita / 3DS, or PS2X_11720_OFF=1) */
int ps2xSsr11720Available(void);
/* 1 = the lit shader should mark the level's surfaces this frame */
int ps2xSsr11720Wanted(void);
/* the pass (run by ps2xSfx11710Run). Keeps the picture's alpha. Returns 1 when it drew */
int ps2xSsr11720Pass(void);

#ifdef __cplusplus
}
#endif

#endif
