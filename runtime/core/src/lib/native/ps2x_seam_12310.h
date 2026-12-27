/* port 12310 (log only; 12-24: "gates need to not have seams in their models" -- at least the hospital's and the
   sanitarium's -- and the Cedar Grove sign outside the sanitarium "looks very low quality ... unreadable"): before any
   fix, measure what the seams are. For each drawn mesh whose texture is on the watch list (the town's iron gates
   TO_Iron_GATE_1/2_RW, the park gates, railings, mesh fence and the sanitarium sign; PS2X_12310_TEX=a,b,c: these
   instead, lower case), once per mesh: its triangles, level or model, the texture's addressing and filter, its UV
   range (how much repeats past the texture's edge), the corners that sit within 2 mm of one another without being the
   same (unwelded = cracks), the open edges with another corner on them (T-junctions, cracks too), the edges shared with
   different UVs on each side (UV seams), the texture's size, alpha (clear / part / solid texels) and how different its
   opposite edges are (a repeating texture whose edges don't match shows a line where it wraps, more so filtered). Each
   watched texture is also written once to logs/tex12310_<name>.tga (to remake the sign from). "[seam] port 12310"
   lines, at most 60. PS2X_12310_OFF=1: nothing. Plain C. */
#ifndef PS2X_SEAM_12310_H
#define PS2X_SEAM_12310_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* whether a texture (lower case) is watched */
int ps2xSeam12310Watched(const char *texture);
/* one mesh: pos / uv 3 and 2 floats a corner, 3 corners a triangle (not indexed); rgba: the texture, top row first
   (NULL if not known); kind: 0 level, 1 model, 2 see-through model */
void ps2xSeam12310Mesh(const void *meshKey, const char *texture, const float *pos, const float *uv, size_t corners,
                       int addrU, int addrV, int filter, int kind, const uint8_t *rgba, int w, int h);

#ifdef __cplusplus
}
#endif

#endif
