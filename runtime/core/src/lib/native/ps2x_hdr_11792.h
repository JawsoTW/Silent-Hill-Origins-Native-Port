/* port 11792 (12-24, the graphics list: "HDR output"): HDR OUTPUT OFF / ON / VIVID in PC SETTINGS > Graphics
   (off by default, never locked, never set by GRAPHICS MODE). VULKAN only (OpenGL and DirectX 9 can't give Windows
   an HDR window), and only when the screen is in HDR (Windows: Settings > Display > Use HDR); anywhere else the line
   shows OFF and can't be turned on, and the game looks as it always did.
     ON     the game's own colours, as in SDR, sent as HDR10 (paper white 203 nits, BT.2408): the same look on an
            HDR screen, no washed-out or dark picture from Windows' SDR-in-HDR mapping
     VIVID  as ON, and the brightest parts (lamps, the flashlight's spot, the sky) lifted smoothly up to 800 nits
   How: the game draws into its own 8-bit window picture as before; at the end of the frame one full-screen pass
   turns it into HDR10 (sRGB -> linear, x 203 nits, VIVID's lift, BT.709 -> BT.2020, the PQ curve) in the window's
   10-bit HDR10 swapchain. Screenshots and read-backs still read the 8-bit picture. Changing it remakes the
   swapchain at the next frame. Off on PS Vita / 3DS. PS2X_11792_OFF=1: never (the line still shows OFF).
   Log lines "[vk] port 11792:". The plumbing is in gfx/ps2x_vk.cpp; this file is the option, the numbers and the
   pass's shaders (SPIR-V, from the GLSL in the comment in ps2x_hdr_11792.c). */
#ifndef PS2X_HDR_11792_H
#define PS2X_HDR_11792_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { kHdr11792Off = 0, kHdr11792On = 1, kHdr11792Vivid = 2 };
int ps2xHdr11792Level(void);
void ps2xHdr11792SetLevel(int level);
int ps2xHdr11792Parse(const char *text);
const char *ps2xHdr11792IniName(int level);
const char *ps2xHdr11792MenuName(int level);
/* 1 = the line can be turned on: VULKAN is drawing and its window can be HDR10 (set by ps2x_vk.cpp) */
int ps2xHdr11792Available(void);
void ps2xHdr11792SetPossible(int possible);
/* 1 = the window should be HDR10 now (on, possible, no off switch) */
int ps2xHdr11792Wanted(void);
/* the pass's push constants: paper white (nits), peak (nits), 1 = VIVID, 0 */
void ps2xHdr11792Constants(float out[4]);
/* the pass's shaders: a full-screen triangle and the HDR10 turn (SPIR-V words) */
const unsigned int *ps2xHdr11792Vs(size_t *bytes);
const unsigned int *ps2xHdr11792Fs(size_t *bytes);

#ifdef __cplusplus
}
#endif

#endif
