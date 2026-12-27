/* port 11780 (12-24: "Also from homecoming, notice we have a model rounding feature. Can we implement that or
   something similar?"; 12-24: no separate OpenGL 4 renderer, the load-time way that works everywhere, DX9 too):
   MODEL ROUNDING in PC SETTINGS > Graphics: OFF (the default: the PS2's shapes), LOW or HIGH. No new model files.
     - each character model (a skinned one: Travis, the people, the creatures; faces with mouth shapes and
       blinks keep theirs) is rounded once as it loads, on the CPU, as PN triangles (Vlachos et al. 2001, the
       way Homecoming's Smooth Models did it): each triangle is split 1 -> 4 (LOW) or 1 -> 9 (HIGH) on a curved
       patch built from its corners and their normals. The shapes are only smoothed: nothing is added or moved
       beyond the curve the model's own normals describe.
     - edge points depend only on the edge's two ends (normals averaged over all vertices at the same place), so
       neighbouring triangles, texture seams and parts stay joined; where the normals disagree (a hard edge: a
       belt, a cuff, a blade) the edge stays straight. Texture, colour, normals and bone weights are blended.
     - the same rounded model is drawn by every renderer (OpenGL, Vulkan, DirectX 9): nothing in the shaders.
   Takes effect for models loaded after the change (the next room). Never locked, never set by GRAPHICS MODE.
   Not on PS Vita / 3DS builds. PS2X_11780_OFF=1: never applied. Log lines "[librw] port 11780:". Plain C. */
#ifndef PS2X_ROUND_11780_H
#define PS2X_ROUND_11780_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kRound11780Off = 0, kRound11780Low = 1, kRound11780High = 2, kRound11780Count = 3 };
/* the option (ini model_rounding=off|low|high) */
int ps2xRound11780Level(void);
void ps2xRound11780SetLevel(int level);
int ps2xRound11780Parse(const char *text);
const char *ps2xRound11780IniName(int level);
const char *ps2xRound11780MenuName(int level);
int ps2xRound11780Available(void);
/* the level to round models loading now with (0: none) */
int ps2xRound11780Wanted(void);

#define PS2X_ROUND11780_MAX_UV 8
/* one mesh (one morph target), as the model has it. pos / nrm: 3 floats a vertex; uv[s]: 2 floats a vertex;
   rgba: 4 bytes a vertex or NULL; bones / weights: 4 a vertex or NULL; tris: 3 indices a triangle, mat one each */
typedef struct
{
    int numVerts, numTris, numUv;
    const float *pos, *nrm;
    const float *uv[PS2X_ROUND11780_MAX_UV];
    const unsigned char *rgba;
    const unsigned char *bones;
    const float *weights;
    const unsigned short *tris;
    const unsigned short *mat;
} Ps2xRound11780In;
/* the rounded mesh: the same layout, the arrays owned by it (ps2xRound11780Free) */
typedef struct
{
    int numVerts, numTris, numUv;
    float *pos, *nrm;
    float *uv[PS2X_ROUND11780_MAX_UV];
    unsigned char *rgba;
    unsigned char *bones;
    float *weights;
    unsigned short *tris;
    unsigned short *mat;
} Ps2xRound11780Out;
/* rounds `in` at `level` (kRound11780Low / High). The first numVerts vertices of the result are the input's, as
   they were. Returns 1 when made; 0 when not (too big for 16-bit indices, no memory, bad data: keep the input) */
int ps2xRound11780Build(const Ps2xRound11780In *in, int level, Ps2xRound11780Out *out);
void ps2xRound11780Free(Ps2xRound11780Out *out);

#ifdef __cplusplus
}
#endif

#endif
