/* port 11770 (12-24: "let's go with your list first"): SURFACE DETAIL in PC SETTINGS > Graphics: OFF (the
   default: the PS2's smooth light), LOW or HIGH. No new texture files: the level's own textures give the bumps.
     - the lit shader reads each level texture's brightness as a small height (bright = raised) and turns the
       surface's facing by it, pixel by pixel. Only the flashlight's light is changed by it (the room's own baked
       light and the dark stay as they are), so cracks, bricks and boards catch the beam.
     - only the level (never characters, faces, monsters, menus or the 2D pictures); it fades out where a texel is
       smaller than a screen pixel (no shimmer far away), and tiny steps (dither, grain) are ignored.
   Never locked, never set by GRAPHICS MODE. Not on PS Vita / 3DS builds.
   PS2X_11770_OFF=1: never applied (the line still shows). Log line "[librw] port 11770:". Plain C. */
#ifndef PS2X_DETAIL_11770_H
#define PS2X_DETAIL_11770_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kDetail11770Off = 0, kDetail11770Low = 1, kDetail11770High = 2, kDetail11770Count = 3 };
/* the option (ini surface_detail=off|low|high) */
int ps2xDetail11770Level(void);
void ps2xDetail11770SetLevel(int level);
int ps2xDetail11770Parse(const char *text);
const char *ps2xDetail11770IniName(int level);
const char *ps2xDetail11770MenuName(int level);
int ps2xDetail11770Available(void);
/* the shader's strength (uDetail11770): 0 = off */
float ps2xDetail11770Amount(void);

#ifdef __cplusplus
}
#endif

#endif
