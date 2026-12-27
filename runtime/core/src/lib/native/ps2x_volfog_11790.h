/* port 11790 (12-24: "Can we have an option to do a Silent Hill 2 style fog as well? soft billowing fog.",
   "we could do higher quality distance fog as well." / "as an option", "could workout volumetric fog as well"): ONE
   fog volume (a pass of port 11710's scene effects base, plain GLSL 330 for OPENGL, VULKAN and DIRECTX 9) behind
   three PC SETTINGS > Graphics options, each on its own and off by default (never locked, never set by GRAPHICS MODE):
     VOLUMETRIC FOG  OFF / LOW / HIGH        the flashlight's beam lights the fog it passes through (marched along each
                                             pixel's view: LOW 8 steps, HIGH 16; no beam where the game has no fog)
     FOG STYLE       ORIGINAL / SOFT DRIFTING outdoors only: the fog drifts and billows (world-fixed noise moving on a
                                             slow wind), thicker and thinner patches around the game's own fog
     DISTANCE FOG QUALITY ORIGINAL / HIGH    the game's fog worked out per pixel (not per corner), dithered (no bands),
                                             a little thicker low down and thinner up high
   The game's fog distance (start, end) and colour stay its own: the volume only moves the fog around the game's
   amount (on average the same), and is never more than all fog. Off on PS Vita / 3DS. PS2X_11790_OFF=1: none of the
   three (the lines still show). Log lines "[librw] port 11790:". */
#ifndef PS2X_VOLFOG_11790_H
#define PS2X_VOLFOG_11790_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kVol11790Off = 0, kVol11790Low = 1, kVol11790High = 2, kVol11790Count = 3 };
/* VOLUMETRIC FOG (ini volumetric_fog=off|low|high) */
int ps2xVol11790Level(void);
void ps2xVol11790SetLevel(int level);
int ps2xVol11790Parse(const char *text);
const char *ps2xVol11790IniName(int level);
const char *ps2xVol11790MenuName(int level);
/* FOG STYLE (ini fog_style=original|drifting): 0 ORIGINAL, 1 SOFT DRIFTING
   port 14405 (12-25: "can you add a real fog setting to the game as a style? something that more matches a modern
   game."): + 2 MODERN (fog_style=modern), indoors and out wherever the game has fog: the fog as modern engines draw it,
   from how much air the view passes through (exponential, not the PS2's straight line) with height (thicker low
   down, thinner up high, as fog lying on the ground), colours and contrast fading first in the middle distance, no
   bands. The game's own fog colour and distance per area: all fog by its end, as before. PS2X_14405_OFF=1: two styles */
int ps2xFogStyle11790Level(void);
void ps2xFogStyle11790SetLevel(int level);
int ps2xFogStyle11790Parse(const char *text);
const char *ps2xFogStyle11790IniName(int level);
const char *ps2xFogStyle11790MenuName(int level);
int ps2xFogStyle14405Count(void); /* port 14405: 3 (2 with PS2X_14405_OFF=1) */
/* DISTANCE FOG QUALITY (ini distance_fog=original|high): 0 ORIGINAL, 1 HIGH */
int ps2xFogQ11790Level(void);
void ps2xFogQ11790SetLevel(int level);
int ps2xFogQ11790Parse(const char *text);
const char *ps2xFogQ11790IniName(int level);
const char *ps2xFogQ11790MenuName(int level);
/* port 12303: how many DISTANCE FOG choices (4: ORIGINAL, HIGH, SMOOTH, DEEP; 2 with PS2X_12303_OFF=1) */
int ps2xFogQ12303Count(void);
/* port 15001: FOG EDGE (ini fog_edge=ps2|soft): 0 PS2 (the game's straight fog line), 1 SOFT (levels off into all fog
   at the end: no edge); ps2xFogEdge15001On() = 0 with PS2X_15001_OFF=1 (no line, level 0) */
int ps2xFogEdge15001On(void);
int ps2xFogEdge15001Level(void);
void ps2xFogEdge15001SetLevel(int level);
int ps2xFogEdge15001Parse(const char *text);
const char *ps2xFogEdge15001IniName(int level);
const char *ps2xFogEdge15001MenuName(int level);

int ps2xVol11790Available(void);
/* 1 = the fog volume's pass runs this frame (any of the three on) */
int ps2xVol11790Wanted(void);
/* 1 = the lit shader works the fog out per pixel (uFogPix11790): whenever the volume runs (it starts from that) */
int ps2xVol11790FogPerPixel(void);
/* the pass (inside port 11710's ps2xSfx11710Run, after REFLECTIONS). 1 = it drew */
int ps2xVol11790Pass(void);

#ifdef __cplusplus
}
#endif

#endif
