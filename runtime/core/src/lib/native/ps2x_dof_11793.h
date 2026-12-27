/* port 11793 (12-24, the graphics list: "cutscene depth of field"): CUTSCENE DEPTH OF FIELD OFF / LOW / HIGH
   in PC SETTINGS > Graphics (off by default, never locked, never set by GRAPHICS MODE). Only while an in-game
   cutscene's camera runs (the game's IGC camera update, 0x183F20, as sho patch 0256 reads it; not gameplay, not the
   films): what's far nearer or farther than the focus goes softly out of focus, like a film camera. The focus is
   whatever the camera looks at (the middle of the picture: the middle of five distances, so one thing passing
   doesn't pull it), followed over a quarter second (a focus pull), snapped at a cut. It fades in and out over
   about a fifth of a second as the cutscene starts and ends. LOW: up to 5 pixels of blur at 720 lines, 10 samples;
   HIGH: up to 10, 16 samples. Whatever's in front of the focus only spreads over what's behind it.
   One pass of port 11710's scene effects base after the weather (11791), plus a 1 x 1 pass that keeps the focus:
   plain GLSL 330 for OPENGL, VULKAN and DIRECTX 9. Off on PS Vita / 3DS. PS2X_11793_OFF=1: never (the line still
   shows). Log lines "[librw] port 11793:". */
#ifndef PS2X_DOF_11793_H
#define PS2X_DOF_11793_H

#ifdef __cplusplus
extern "C" {
#endif

int ps2xDof11793Level(void);
void ps2xDof11793SetLevel(int level);
int ps2xDof11793Parse(const char *text);
const char *ps2xDof11793IniName(int level);
const char *ps2xDof11793MenuName(int level);
int ps2xDof11793Available(void);
/* 1 = the pass may run (on, no off switch) */
int ps2xDof11793Wanted(void);
/* the pass (inside port 11710's ps2xSfx11710Run, after the weather). 1 = it drew */
int ps2xDof11793Pass(void);
/* port 12313: the focus from the characters in the picture. Wanted: 1 = give it this frame's character boxes (the
   pass is on, no PS2X_12313_OFF=1). Set: n boxes of 6 floats (world min x y z, max x y z), the frame's world ->
   camera rows (Ps2xSfx11710Frame view) and its projection's x / y scale (m0, m5); no box in the picture = the old way */
int ps2xDofSubject12313Wanted(void);
void ps2xDofSubject12313Set(const float *boxes, int n, const float view[12], float p0, float p5);

#ifdef __cplusplus
}
#endif

#endif
