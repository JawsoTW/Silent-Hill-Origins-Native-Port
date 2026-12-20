/* port 10801: breakable floor / stair pieces fitted into the level's hole (plain C). See ps2x_seam_10801.c. */
#ifndef PS2X_SEAM_10801_H
#define PS2X_SEAM_10801_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* pw: the piece's corners in world space (x y z, 3 floats each, n corners, 3 per triangle), changed in place.
   prgba: the piece's colours (4 bytes each), written for the corners moved onto (or found on) a level edge.
   lw / lrgba: the level's triangles next to the piece (ln corners, 3 per triangle) with their baked colours.
   maxSnap: how far (m) an outline corner may move onto a level edge; maxLift: how far (m) a corner sitting below
   the floor around it is lifted; maxSnapPiece: how far (m) an outline corner may move onto another plank's edge
   (the cracks between the piece's own planks). Returns the number of corners moved or lifted. */
int ps2xSeam10801Fit(float *pw, uint8_t *prgba, size_t n, const float *lw, const uint8_t *lrgba, size_t ln, float maxSnap,
                     float maxLift, float maxSnapPiece);

/* a RenderWare matrix (right, up, at, pos; 4 floats each) applied the other way: world point -> the model's space */
void ps2xSeam10801ToLocal(const float *mat, const float *w, float *out);

#ifdef __cplusplus
}
#endif
#endif
