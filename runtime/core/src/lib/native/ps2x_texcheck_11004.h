/* port 11004 (12-19: "How would we test if textures are wrong like the elevator for example?"): the stale
 * texture check. Plain C: the comparing, the per-run memory of what was already reported, and the log lines. The
 * GPU reads are in ps2x_librw_draw.cpp (check11004). Off unless PS2X_11004_ON=1 (autotest.bat turns it on): it reads
 * textures back from the GPU, which would add small hitches in normal play. PS2X_11004_OFF=1 wins over _ON. */
#ifndef PS2X_TEXCHECK_11004_H
#define PS2X_TEXCHECK_11004_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int ps2xTexCheck11004On(void);
/* textures to check per window frame (PS2X_11004_PER_FRAME, default 2, 1-16) */
int ps2xTexCheck11004PerFrame(void);
/* texels of a w x h picture that differ. gpu: rows of gpuStride bytes, bottom row first (as uploaded); src: the
 * bridge's picture, top row first, w * 4 bytes a row. Only the w x h corner of gpu is read. rgbOnly: alpha not
 * compared (an opaque copy has alpha 255) */
size_t ps2xTexCheck11004Diff(const uint8_t *gpu, size_t gpuStride, const uint8_t *src, int w, int h, int rgbOnly);
/* one stale texture: logged once per (texture, how) a run, at most 64 lines. how: "own texture", "array 9950 layer"... */
void ps2xTexCheck11004Report(const char *name, const char *how, const char *room, size_t diff, size_t total);
/* counts for the 30 s summary line */
void ps2xTexCheck11004Count(int checked, int stale, int skipped);
/* once a window frame: the summary line every 30 s (nowMs: any steady clock in ms) */
void ps2xTexCheck11004Tick(int64_t nowMs);

#ifdef __cplusplus
}
#endif

#endif
