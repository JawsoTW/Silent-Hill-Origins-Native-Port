/* port 12406: the level's wall normals smoothed (port 2500, PS2 BUG FIXES) with a few big arrays instead of one small
 * list per corner point (that made ~100,000 small memory requests at each room load). Plain C. Same results.
 * PS2X_12406_OFF=1: the old way. */
#ifndef PS2X_SMOOTH_12406_H
#define PS2X_SMOOTH_12406_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* one texture group of the level: pos = x, y, z per corner (3 corners per triangle), floats = how many floats pos
 * has; nrm = the normals (same size as pos) or NULL when the group has none */
typedef struct ShoSmoothMesh12406
{
    const float *pos;
    float *nrm;
    size_t floats;
} ShoSmoothMesh12406;

int ps2xSmooth12406On(void);

/* smooths nrm in place like port 2500 did; returns 0 when memory ran out (nothing changed), else 1 and the counts */
int ps2xSmooth12406(ShoSmoothMesh12406 *meshes, size_t count, float keepCos, float sameFace, size_t *changed,
                    size_t *total);

#ifdef __cplusplus
}
#endif

#endif
