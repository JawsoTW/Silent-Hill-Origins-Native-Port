/* port 11900 (12-23: "a better map joiner, our own that is better than the normal one, so there's no lines and
   it's a lot more clear looking when zoomed out"): THE MAP SCREEN'S TILES JOINED INTO WHOLE MAP PICTURES.
   The map file (CMI1, 0x2C0E0 bytes, read to 0x6CBF80 by LoadFont_196698 = really LoadMap) holds a 512 x 512 4-bit
   tile atlas (+0xC0E0, 32 x 8 blocks of 16-byte rows), two 16-colour palettes (+0x20 for the 32-pixel layer, +0x60
   for the 16-pixel layer) and two grids of tile words (+0xA0E0: 32-pixel layer, (width >> 5) a row; +0x20E0:
   16-pixel layer, (width >> 4) a row). DrawMapView_195C18 draws every word that isn't -1 as its own sprite: atlas
   texels (word & 0x1FF, (word >> 9) & 0x1FF) and 16 on from there, on 32 or 16 map pixels. Drawn one by one, a
   tile's edge reads the atlas cell next to it in the atlas, not the tile next to it on the map, and drawn smaller
   than one texel a pixel nearest-sampled tiles shimmer and break up.
   Here each layer is built once per map, as the game would draw it at full size, into one picture of its own
   (the 32-pixel layer at half size: its 16 texels cover 32 map pixels, so nothing is lost): neighbouring tiles are
   neighbours in the picture too. The picture gets smaller copies (mipmaps) so a zoomed-out map is drawn smooth and
   clear. Colours and alpha are the game's (alpha 0x80 - min(r, g, b) / 2 on the GS's 0x80 = opaque scale, as 4416).
   Plain C, no game calls. The draw (ps2_runtime.cpp) keeps the game's own sprite corners. PS2X_11900_OFF=1: as before */
#ifndef PS2X_MAPJOIN_11900_H
#define PS2X_MAPJOIN_11900_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define PS2X_MAPJOIN_FILE_BYTES_11900 0x2C0E0u
/* 1 unless PS2X_11900_OFF=1 */
int ps2xMapJoin11900On(void);
/* the joined picture of `layer` (0: the 32-pixel tiles, 1: the 16-pixel tiles): its size in texels and how many map
   pixels it spans. 0 when the file's header doesn't fit its grids */
int ps2xMapJoinSize11900(const uint8_t *cmi, int layer, int *texW, int *texH, int *mapW, int *mapH);
/* a hash of the whole map file (palettes, grids and atlas), to know a new map */
uint64_t ps2xMapJoinHash11900(const uint8_t *cmi);
/* builds `layer` into out (texW * texH * 4 bytes, RGBA, alpha 0x80 = opaque; no tile: white, alpha 0). 1 = done */
int ps2xMapJoinBuild11900(const uint8_t *cmi, int layer, uint8_t *out);
#ifdef __cplusplus
}
#endif
#endif
