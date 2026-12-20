/* port 10808: breakable floor pieces welded into one surface (plain C). See ps2x_weld_10808.c. */
#ifndef PS2X_WELD_10808_H
#define PS2X_WELD_10808_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* The result for one part of the group: corners (3 per triangle) in world space, and for each corner the group triangle
   it came from and its weights over that triangle's three corners (to carry uv / colour / normal over). */
typedef struct Ps2xWeld10808Out
{
    size_t n;     /* corners */
    float *pos;   /* 3 per corner, world space */
    int *tri;     /* per corner: the group triangle it lies in */
    float *bary;  /* 3 per corner: weights over that triangle's corners */
} Ps2xWeld10808Out;

/* pw: the whole group's corners in world space (n corners, 3 per triangle), already fitted by ps2xSeam10801Fit; changed
   in place (corners moved onto a neighbour's edge). owner: per triangle, which part (atomic) it belongs to.
   lw: the level's triangles next to the group (ln corners). moveTol: how far (m) a corner may move onto another
   triangle's edge; onTol: a corner closer than this to an edge is on it (that edge is split there).
   want: the part to write to out (its triangles, split). Returns the number of edges split in that part, -1 on error.
   Free out with ps2xWeld10808Free. */
int ps2xWeld10808(float *pw, size_t n, const int *owner, const float *lw, size_t ln, float moveTol, float onTol, int want,
                  Ps2xWeld10808Out *out);
/* port 10809: as ps2xWeld10808, and outline corners that sit in the middle of an upright level face's edge (ww: the
   level's triangles of any texture next to the group, wn corners) go `tuck` (m) behind that face, away from the group. */
int ps2xWeld10809(float *pw, size_t n, const int *owner, const float *lw, size_t ln, const float *ww, size_t wn, float tuck,
                  float moveTol, float onTol, int want, Ps2xWeld10808Out *out);
void ps2xWeld10808Free(Ps2xWeld10808Out *out);

#ifdef __cplusplus
}
#endif
#endif
