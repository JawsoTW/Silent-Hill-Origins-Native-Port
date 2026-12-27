/* ports 12304 / 12305 (12-24: "we can make better fog", with a Silent Hill 2 style fog brief and pictures;
   "For it where it can be fit"): two more lines for port 11790's fog volume (the same pass of port 11710's scene
   effects base, plain GLSL 330 for OPENGL, VULKAN and DIRECTX 9), each off by default, never locked:
     GROUND FOG    OFF / LOW / HIGH   outdoors: thicker fog lying on the ground, thinning with height (the ground
                                      found in the picture each frame: the lowest upward-facing surface seen low on
                                      the screen), drifting with FOG STYLE's wind
     LIGHTS IN FOG OFF / ON           the game's bright surfaces (lit windows, lamps, screens, anything near white)
                                      glow softly into the fog around them, more the foggier it is there (nothing
                                      where the game has no fog; the flashlight's own spot near Travis is not in fog)
   Only where the game has fog; its colour and distances stay its own. Off on PS Vita / 3DS.
   PS2X_12304_OFF=1 / PS2X_12305_OFF=1: never drawn (the lines still show). */
#ifndef PS2X_FOG_12304_H
#define PS2X_FOG_12304_H

#ifdef __cplusplus
extern "C" {
#endif

/* GROUND FOG (ini ground_fog=off|low|high) */
int ps2xGroundFog12304Available(void);
int ps2xGroundFog12304Level(void);
void ps2xGroundFog12304SetLevel(int level);
int ps2xGroundFog12304Parse(const char *text);
const char *ps2xGroundFog12304IniName(int level);
const char *ps2xGroundFog12304MenuName(int level);
/* LIGHTS IN FOG (ini fog_lights=off|on) */
int ps2xFogLights12305Available(void);
int ps2xFogLights12305Level(void);
void ps2xFogLights12305SetLevel(int level);
int ps2xFogLights12305Parse(const char *text);
const char *ps2xFogLights12305IniName(int level);
const char *ps2xFogLights12305MenuName(int level);

#ifdef __cplusplus
}
#endif

#endif
