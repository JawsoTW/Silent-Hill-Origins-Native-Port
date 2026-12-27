/* port 11750 (12-24: "let's go with your list first"): SHARPENING in PC SETTINGS > Graphics: OFF (the default),
   10 ... 100. A contrast-adaptive sharpen (in the manner of AMD FidelityFX CAS) over the finished 3D picture, after
   ANTI-ALIASING and UPSCALING (port 8000's chain), so soft texture detail comes back. It sharpens soft detail more and
   edges that are already crisp less, so no halos; differences smaller than a film-grain step are left alone, so
   FILM GRAIN does not get louder. When FSR's last pass runs in the paste (8004) the sharpen runs just before it.
   Never locked, never set by GRAPHICS MODE. Not on PS Vita / 3DS builds.
   PS2X_11750_OFF=1: never runs (the line still shows). Log lines "[pc] port 11750:". Plain C. */
#ifndef PS2X_SHARPEN_11750_H
#define PS2X_SHARPEN_11750_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kSharpen11750Count = 11 }; /* 0 OFF, 1..10 = 10..100 */
/* the option (ini sharpening=0..100, in steps of 10; off = 0) */
int ps2xSharpen11750Level(void);
void ps2xSharpen11750SetLevel(int level);
int ps2xSharpen11750Parse(const char *text);
const char *ps2xSharpen11750IniName(int level);
const char *ps2xSharpen11750MenuName(int level);
int ps2xSharpen11750Available(void);
int ps2xSharpen11750Wanted(void);
/* the shader's strength, 0..1 (the level / 10) */
float ps2xSharpen11750Amount(void);
/* the fragment shader (GLSL 330, the 2D drawing's inputs: fragTexCoord, fragColor, texture0; uniforms uTexel = 1 /
   size, uAmount = 0..1) */
const char *ps2xSharpen11750Shader(void);
/* port 12306: 1 = the line is CLARITY (local contrast, the shader above is its); 0 with PS2X_12306_OFF=1 (SHARPENING) */
int ps2xClarity12306On(void);

#ifdef __cplusplus
}
#endif

#endif
