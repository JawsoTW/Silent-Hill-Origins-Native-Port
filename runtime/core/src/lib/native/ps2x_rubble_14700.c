/* port 14700 (PS2 BUG FIXES): the town's rubble yard (to_ca and to_ca_r, RubbleCam01 / RubbleCam05 views) has three
   faults in the original level data, the same on the PS2 and PSP discs (checked 12-26 from SH.ARC on the Ally):
   - a cliff panel by the fence (to_roadcliff2_tiled_rw_ps2 + an untextured piece, sector 5, x 27.2..28.6,
     z -82.2) baked pure black (0,0,0) while the cliff around it is 37..143: a black slab like a hole;
   - a small road shard (to_brokenroad_2d_rw_ps2, 8 x 10 cm at x 24.35 z -81.1) baked 6..20 in road of ~143;
   - a real hole: an L-shaped crack 0.25 m wide at the collapsed pavement corner (x 24.2..25.9, z -87.7..-86.2),
     and the same piece copied at x 31.2..32.9, z 63.3..64.7. All 6 corners exist but no triangle spans the gap,
     so the black clear shows through.
   The black corners take the lit level's colour next to them, and each crack gets its 4 missing triangles
   (both facings). Nothing else changes; a world without these exact spots is left alone. */
#include "ps2x_rubble_14700.h"
#include <math.h>
#include <string.h>

typedef struct Spot14700
{
    float lo[3], hi[3];       /* the dark corners' box */
    const char *tex[2];       /* textures the dark corners may have (NULL: any) */
    const char *donorTex;     /* the texture colours are taken from (NULL: any) */
    float reach;              /* how far (m) donors may be */
} Spot14700;

static const Spot14700 kSpots[] = {
    /* the black cliff panel */
    {{27.16f, -8.24f, -82.26f}, {28.63f, 2.71f, -82.09f}, {"to_roadcliff2_tiled_rw_ps2", ""}, "to_roadcliff2_tiled_rw_ps2", 2.5f},
    /* the dark shard in the road */
    {{24.28f, -0.70f, -81.17f}, {24.42f, -0.62f, -81.01f}, {"to_brokenroad_2d_rw_ps2", NULL}, "to_brokenroad_2d_rw_ps2", 1.0f},
};

/* the cracks' corners, in loop order P1 P2 P6 P5 P4 P3 as listed P1..P6 */
static const float kCrack[2][6][3] = {
    {{24.223f, -1.971f, -87.692f}, {24.481f, -1.887f, -87.668f}, {24.475f, -1.144f, -86.249f},
     {25.894f, -0.953f, -87.057f}, {25.894f, -1.064f, -87.165f}, {24.642f, -1.010f, -86.507f}},
    {{32.887f, -1.971f, 64.720f}, {32.628f, -1.887f, 64.697f}, {32.634f, -1.330f, 63.277f},
     {31.216f, -0.953f, 64.086f}, {31.216f, -1.064f, 64.193f}, {32.467f, -1.196f, 63.535f}},
};
/* the 4 triangles across each crack (corner numbers 1..6) */
static const int kCrackTris[4][3] = {{3, 4, 5}, {3, 5, 6}, {1, 3, 6}, {1, 6, 2}};

#define DARK14700 20   /* a corner this dark (max of R G B) is the fault */
#define LIT14700 32    /* a donor at least this bright */
#define NEAR14700 0.015f

static int texIs(const char *t, const char *want)
{
    return want && strcmp(t ? t : "", want) == 0;
}

static int inBox(const float *p, const float *lo, const float *hi)
{
    return p[0] >= lo[0] && p[0] <= hi[0] && p[1] >= lo[1] && p[1] <= hi[1] && p[2] >= lo[2] && p[2] <= hi[2];
}

static int maxRgb(const uint8_t *c)
{
    int v = c[0];
    if (c[1] > v)
        v = c[1];
    if (c[2] > v)
        v = c[2];
    return v;
}

static float dist2(const float *a, const float *b)
{
    const float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
    return dx * dx + dy * dy + dz * dz;
}

/* the colour of the 8 nearest lit donors around p (inverse-distance weighted); 0 when none in reach */
static int donorColour(const Ps2xRubbleMesh14700 *m, size_t count, const float *p, const char *donorTex, float reach,
                       const float *skipLo, const float *skipHi, uint8_t out[3])
{
    float bestD[8];
    const uint8_t *bestC[8];
    int have = 0, i;
    size_t mi, v;
    const float r2 = reach * reach;
    for (mi = 0; mi < count; ++mi)
    {
        const Ps2xRubbleMesh14700 *mm = &m[mi];
        if (!mm->usable || !mm->rgba)
            continue;
        if (donorTex && !texIs(mm->texture, donorTex))
            continue;
        for (v = 0; v < mm->n; ++v)
        {
            const float *q = &mm->pos[v * 3];
            const uint8_t *c = &mm->rgba[v * 4];
            float d;
            if (maxRgb(c) < LIT14700 || (skipLo && inBox(q, skipLo, skipHi)))
                continue;
            d = dist2(p, q);
            if (d > r2)
                continue;
            if (have < 8)
            {
                bestD[have] = d;
                bestC[have++] = c;
            }
            else
            {
                int worst = 0;
                for (i = 1; i < 8; ++i)
                    if (bestD[i] > bestD[worst])
                        worst = i;
                if (d < bestD[worst])
                {
                    bestD[worst] = d;
                    bestC[worst] = c;
                }
            }
        }
    }
    if (!have)
        return 0;
    {
        float sum[3] = {0.0f, 0.0f, 0.0f}, wsum = 0.0f;
        for (i = 0; i < have; ++i)
        {
            const float w = 1.0f / (sqrtf(bestD[i]) + 0.05f);
            sum[0] += w * bestC[i][0];
            sum[1] += w * bestC[i][1];
            sum[2] += w * bestC[i][2];
            wsum += w;
        }
        for (i = 0; i < 3; ++i)
        {
            const float c = sum[i] / wsum + 0.5f;
            out[i] = (uint8_t)(c > 255.0f ? 255.0f : c);
        }
    }
    return 1;
}

int ps2xRubble14700Recolor(Ps2xRubbleMesh14700 *m, size_t count)
{
    int changed = 0;
    size_t s, mi, v;
    for (s = 0; s < sizeof(kSpots) / sizeof(kSpots[0]); ++s)
    {
        const Spot14700 *sp = &kSpots[s];
        for (mi = 0; mi < count; ++mi)
        {
            Ps2xRubbleMesh14700 *mm = &m[mi];
            if (!mm->usable || !mm->rgba || !(texIs(mm->texture, sp->tex[0]) || texIs(mm->texture, sp->tex[1])))
                continue;
            for (v = 0; v < mm->n; ++v)
            {
                uint8_t *c = &mm->rgba[v * 4];
                uint8_t nc[3];
                if (!inBox(&mm->pos[v * 3], sp->lo, sp->hi) || maxRgb(c) > DARK14700)
                    continue;
                if (donorColour(m, count, &mm->pos[v * 3], sp->donorTex, sp->reach, sp->lo, sp->hi, nc))
                {
                    c[0] = nc[0];
                    c[1] = nc[1];
                    c[2] = nc[2];
                    ++changed;
                }
            }
        }
    }
    /* the cracks' own edge corners that came out near black (P6 of the first is 13,14,14) */
    for (s = 0; s < 2; ++s)
    {
        int k;
        for (k = 0; k < 6; ++k)
            for (mi = 0; mi < count; ++mi)
            {
                Ps2xRubbleMesh14700 *mm = &m[mi];
                if (!mm->usable || !mm->rgba)
                    continue;
                for (v = 0; v < mm->n; ++v)
                {
                    uint8_t *c = &mm->rgba[v * 4];
                    uint8_t nc[3];
                    if (dist2(&mm->pos[v * 3], kCrack[s][k]) > NEAR14700 * NEAR14700 || maxRgb(c) > DARK14700)
                        continue;
                    if (donorColour(m, count, kCrack[s][k], NULL, 1.0f, NULL, NULL, nc))
                    {
                        c[0] = nc[0];
                        c[1] = nc[1];
                        c[2] = nc[2];
                        ++changed;
                    }
                }
            }
    }
    return changed;
}

/* the corner nearest p in mesh mi (any distance); -1 when the mesh is empty */
static long nearestIn(const Ps2xRubbleMesh14700 *mm, const float *p, float *d2out)
{
    long best = -1;
    float bd = 1e30f;
    size_t v;
    for (v = 0; v < mm->n; ++v)
    {
        const float d = dist2(&mm->pos[v * 3], p);
        if (d < bd)
        {
            bd = d;
            best = (long)v;
        }
    }
    if (d2out)
        *d2out = bd;
    return best;
}

int ps2xRubble14700Fill(const Ps2xRubbleMesh14700 *m, size_t count, Ps2xRubbleTri14700 *out, int maxOut)
{
    int made = 0;
    size_t s, mi;
    for (s = 0; s < 2; ++s)
    {
        float corner[6][3];
        uint8_t colour[6][4];
        int k, found = 0, host = -1, hostCount = -1, hostPlain = 0, t;
        /* every corner must be in this world (to 1.5 cm): its exact place and its (brightest) colour */
        for (k = 0; k < 6; ++k)
        {
            int ok = 0, bright = -1;
            for (mi = 0; mi < count; ++mi)
            {
                float d2;
                long v;
                if (!m[mi].usable || !m[mi].rgba)
                    continue;
                v = nearestIn(&m[mi], kCrack[s][k], &d2);
                if (v < 0 || d2 > NEAR14700 * NEAR14700)
                    continue;
                if (maxRgb(&m[mi].rgba[v * 4]) > bright)
                {
                    bright = maxRgb(&m[mi].rgba[v * 4]);
                    memcpy(corner[k], &m[mi].pos[v * 3], sizeof(corner[k]));
                    memcpy(colour[k], &m[mi].rgba[v * 4], 4);
                    colour[k][3] = 255;
                }
                ok = 1;
            }
            found += ok;
        }
        if (found != 6)
            continue;
        /* the group the triangles join: the untextured skirt if it owns a corner (no texture to stretch), else the
           textured group owning the most corners */
        for (mi = 0; mi < count; ++mi)
        {
            int own = 0;
            const int plain = !(m[mi].texture && m[mi].texture[0]);
            if (!m[mi].usable || !m[mi].rgba)
                continue;
            for (k = 0; k < 6; ++k)
            {
                float d2;
                if (nearestIn(&m[mi], corner[k], &d2) >= 0 && d2 <= NEAR14700 * NEAR14700)
                    ++own;
            }
            if (!own)
                continue;
            if (host < 0 || (plain && !hostPlain) || (plain == hostPlain && own > hostCount))
            {
                host = (int)mi;
                hostCount = own;
                hostPlain = plain;
            }
        }
        if (host < 0)
            continue;
        for (t = 0; t < 4; ++t)
        {
            int face;
            const int *c3 = kCrackTris[t];
            float nrm[3];
            {
                const float *a = corner[c3[0] - 1], *b = corner[c3[1] - 1], *c = corner[c3[2] - 1];
                const float e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e2[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
                float len;
                nrm[0] = e1[1] * e2[2] - e1[2] * e2[1];
                nrm[1] = e1[2] * e2[0] - e1[0] * e2[2];
                nrm[2] = e1[0] * e2[1] - e1[1] * e2[0];
                len = sqrtf(nrm[0] * nrm[0] + nrm[1] * nrm[1] + nrm[2] * nrm[2]);
                if (len < 1e-9f)
                    continue;
                if (nrm[1] < 0.0f) /* facing up, out of the ground */
                    len = -len;
                nrm[0] /= len;
                nrm[1] /= len;
                nrm[2] /= len;
            }
            for (face = 0; face < 2; ++face) /* both facings: the level's culling side doesn't matter */
            {
                Ps2xRubbleTri14700 *o;
                int j;
                if (made >= maxOut)
                    return made;
                o = &out[made++];
                memset(o, 0, sizeof(*o));
                o->mesh = host;
                memcpy(o->nrm, nrm, sizeof(nrm));
                for (j = 0; j < 3; ++j)
                {
                    const int k1 = c3[face ? 2 - j : j] - 1;
                    long v = nearestIn(&m[host], corner[k1], NULL);
                    memcpy(&o->pos[j * 3], corner[k1], sizeof(corner[k1]));
                    memcpy(&o->rgba[j * 4], colour[k1], 4);
                    if (m[host].uv && v >= 0)
                    {
                        o->uv[j * 2] = m[host].uv[v * 2];
                        o->uv[j * 2 + 1] = m[host].uv[v * 2 + 1];
                    }
                }
            }
        }
    }
    return made;
}
