/* port 14700: town rubble yard holes and black spots in the original level data (plain C). See ps2x_rubble_14700.c. */
#ifndef PS2X_RUBBLE_14700_H
#define PS2X_RUBBLE_14700_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* one texture group of a converted level world: 3 corners per triangle, not indexed */
typedef struct Ps2xRubbleMesh14700
{
    const char *texture; /* lower case, "" for none */
    float *pos;          /* x y z per corner */
    float *uv;           /* u v per corner (may be NULL) */
    uint8_t *rgba;       /* baked colour per corner */
    size_t n;            /* corners */
    int usable;          /* 0: skip (see-through or not prelit) */
} Ps2xRubbleMesh14700;

/* one triangle to add to mesh `mesh` */
typedef struct Ps2xRubbleTri14700
{
    int mesh;
    float pos[9];
    float uv[6];
    uint8_t rgba[12];
    float nrm[3];
} Ps2xRubbleTri14700;

/* Black corners at the known spots take the colour of the lit level next to them. Returns corners changed. */
int ps2xRubble14700Recolor(Ps2xRubbleMesh14700 *m, size_t count);

/* The two known cracks (their 6 corners all present in this world) as triangles, both facings.
   Writes up to maxOut triangles, returns how many. */
int ps2xRubble14700Fill(const Ps2xRubbleMesh14700 *m, size_t count, Ps2xRubbleTri14700 *out, int maxOut);

#ifdef __cplusplus
}
#endif
#endif
