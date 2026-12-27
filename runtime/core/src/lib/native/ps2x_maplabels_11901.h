/* port 11901 (12-24: "can the map somehow be cleaned up to make the text on it look clearer?", he chose the
   labels drawn again with a look-alike font, Spectral Regular for the serif words and Arimo for the plain ones, and
   12-24: "Make an HD fonts toggle as well for the maps and all of the rest of the game in one toggle"): THE MAP
   SCREEN'S WORDS DRAWN SHARP, UNDER HD FONTS.
   Each map's 16-pixel layer (the ink: words and frames, joined into one picture by port 11900) has a label list in
   gamedata\map_labels\<key>.txt and its letters in <key>.png (made by tools\build_map_labels.py from the map files
   and two SIL Open Font License fonts; the key is a hash of the joined picture's alpha, so the map files whose ink is
   the same, like a map's normal and dark copies, share a list). The list says which ink texels are the old words
   ("e row x0 x1": made clear in the joined picture) and where each new word goes ("q" lines: a map rectangle and its
   place in the letters' picture, 4 texels a map pixel, drawn smooth). Plain C, no game calls; ps2_runtime.cpp loads
   the files and draws the quads with the map. Off: HD FONTS ORIGINAL, or PS2X_11901_OFF=1 */
#ifndef PS2X_MAPLABELS_11901_H
#define PS2X_MAPLABELS_11901_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct
{
    float mx0, my0, mx1, my1; /* map pixels (the 16-pixel layer's, 0..map width) */
    float ax0, ay0, ax1, ay1; /* texels in the letters' picture */
} Ps2xMapLabelQuad11901;
/* 1 unless PS2X_11901_OFF=1 */
int ps2xMapLabels11901On(void);
/* the key of a joined 16-pixel picture (w * h RGBA texels, w * h a multiple of 8): over its alpha bytes, 8 at a time
   as a little-endian word w: h ^= w; h *= 0x100000001B3; h ^= h >> 29 (from 0xCBF29CE484222325) */
uint64_t ps2xMapLabelsKey11901(const uint8_t *rgba, int w, int h);
/* reads a label list (text, len bytes). With rgba set, its erase spans are made clear there (white, alpha 0). Fills
   up to maxQ quads into q (may be NULL to count) and the letters' picture size. The number of quads, -1 = not a list */
int ps2xMapLabelsParse11901(const char *text, size_t len, uint8_t *rgba, int w, int h, int *atlasW, int *atlasH,
                            Ps2xMapLabelQuad11901 *q, int maxQ);
/* the letters' picture (n texels, RGBA 0..255) to the GS's alpha scale (0x80 = opaque), in place */
void ps2xMapLabelsAlpha11901(uint8_t *rgba, size_t n);
#ifdef __cplusplus
}
#endif
#endif
