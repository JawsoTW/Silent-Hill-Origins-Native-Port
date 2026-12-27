/* port 11760 (12-24: "let's go with your list first"): TEXTURE QUALITY in PC SETTINGS > Graphics: ORIGINAL (the
   default: each texture read as the game reads it) or SHARP. No new texture files: the game's own pictures, read better.
     - close up (a texel bigger than a screen pixel), the level's and models' smooth textures are read "sharp bilinear":
       each texel stays crisp, with a one-pixel soft edge between texels (no smear, no blocky stair steps). Further away
       nothing changes. Nearest (pixel-sharp) textures are unchanged anyway.
     - the small copies (mipmaps) librw makes itself for a texture (AUTOMIPMAP, RGBA 8-bit) are made here instead: in
       linear light (not darker than the picture) and weighted by alpha (cut-out edges don't go dark or grow halos).
       Textures that carry their own small copies keep them. Only textures made after the change get new copies.
   Never locked, never set by GRAPHICS MODE. Not on PS Vita / 3DS builds.
   PS2X_11760_OFF=1: never applied (the line still shows). Log lines "[librw] port 11760:". Plain C. */
#ifndef PS2X_TEXQ_11760_H
#define PS2X_TEXQ_11760_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kTexQ11760Original = 0, kTexQ11760Sharp = 1, kTexQ11760Count = 2 };
/* the option (ini texture_quality=original|sharp) */
int ps2xTexQ11760Level(void);
void ps2xTexQ11760SetLevel(int level);
int ps2xTexQ11760Parse(const char *text);
const char *ps2xTexQ11760IniName(int level);
const char *ps2xTexQ11760MenuName(int level);
int ps2xTexQ11760Available(void);
int ps2xTexQ11760Wanted(void);

/* the small copies of an RGBA 8-bit picture (w x h, rows packed), from level 1 down to 1 x 1, each handed to put()
   (level, its size, its pixels; valid during the call). Returns the number of levels made (0: none: not wanted, or
   no memory: the caller makes them its own way) */
typedef void (*Ps2xTexQ11760Put)(int level, int w, int h, const unsigned char *rgba, void *user);
int ps2xTexQ11760Mips(const unsigned char *rgba, int w, int h, Ps2xTexQ11760Put put, void *user);

#ifdef __cplusplus
}
#endif

#endif
