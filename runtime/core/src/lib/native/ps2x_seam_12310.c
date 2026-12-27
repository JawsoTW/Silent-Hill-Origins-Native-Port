/* port 12310: seam and texture measure, log only (see ps2x_seam_12310.h). Plain C. */
#include "ps2x_seam_12310.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
    kKeys12310 = 512,     /* meshes remembered (logged once each) */
    kTex12310 = 32,       /* textures written */
    kMaxTris12310 = 1500, /* bigger meshes: counts only, no pair checks */
    kLines12310 = 60
};

static const void *g_seen12310[kKeys12310];
static int g_seenN12310 = 0;
static char g_texDone12310[kTex12310][64];
static int g_texDoneN12310 = 0;
static int g_lines12310 = 0;

static int off12310(void)
{
    static int s = -1;
    if (s < 0)
    {
        const char *e = getenv("PS2X_12310_OFF");
        s = e && e[0] == '1';
        fprintf(stderr, "[seam] port 12310: %s\n", s ? "off (PS2X_12310_OFF=1)"
                                                    : "measuring the gates' and sign's meshes and textures once each (log only; PS2X_12310_TEX=a,b: other textures)");
    }
    return s;
}

int ps2xSeam12310Watched(const char *t)
{
    static const char *kDefault = "to_iron_gate_1_rw,to_iron_gate_2_rw,town_park_gate_002,town_park_gate_003,"
                                  "sanitioriumsign_rw,to_sanitorium_railing_rw,to_railings_rw,to_meshfence,to_meshfence_ps2,to_meshfence_top";
    if (!t || !t[0] || off12310())
        return 0;
    const char *list = getenv("PS2X_12310_TEX");
    if (!list || !list[0])
        list = kDefault;
    const size_t n = strlen(t);
    for (const char *p = list; *p;)
    {
        const char *c = strchr(p, ',');
        const size_t len = c ? (size_t)(c - p) : strlen(p);
        if (len == n && strncmp(p, t, n) == 0)
            return 1;
        if (!c)
            break;
        p = c + 1;
    }
    return 0;
}

static void writeTga12310(const char *name, const uint8_t *rgba, int w, int h)
{
    for (int i = 0; i < g_texDoneN12310; ++i)
        if (strcmp(g_texDone12310[i], name) == 0)
            return;
    if (g_texDoneN12310 >= kTex12310)
        return;
    snprintf(g_texDone12310[g_texDoneN12310++], 64, "%s", name);
    char path[160];
    snprintf(path, sizeof path, "logs/tex12310_%s.tga", name);
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    uint8_t hd[18] = {0};
    hd[2] = 2; /* uncompressed true colour */
    hd[12] = (uint8_t)(w & 0xFF);
    hd[13] = (uint8_t)(w >> 8);
    hd[14] = (uint8_t)(h & 0xFF);
    hd[15] = (uint8_t)(h >> 8);
    hd[16] = 32;
    hd[17] = 0x28; /* top row first, 8 alpha bits */
    fwrite(hd, 1, 18, f);
    for (int i = 0; i < w * h; ++i)
    {
        const uint8_t px[4] = {rgba[i * 4 + 2], rgba[i * 4 + 1], rgba[i * 4 + 0], rgba[i * 4 + 3]};
        fwrite(px, 1, 4, f);
    }
    fclose(f);
}

typedef struct
{
    float x, y, z, u, v;
} Corner12310;

static float d2_12310(const Corner12310 *a, const Corner12310 *b)
{
    const float dx = a->x - b->x, dy = a->y - b->y, dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}
/* the distance squared from p to the segment a-b, and where along it (0..1) */
static float segD2_12310(const Corner12310 *p, const Corner12310 *a, const Corner12310 *b, float *t)
{
    const float ex = b->x - a->x, ey = b->y - a->y, ez = b->z - a->z;
    const float l2 = ex * ex + ey * ey + ez * ez;
    if (l2 <= 0.0f)
    {
        *t = 0.0f;
        return d2_12310(p, a);
    }
    float s = ((p->x - a->x) * ex + (p->y - a->y) * ey + (p->z - a->z) * ez) / l2;
    *t = s;
    s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
    const float qx = a->x + ex * s - p->x, qy = a->y + ey * s - p->y, qz = a->z + ez * s - p->z;
    return qx * qx + qy * qy + qz * qz;
}

void ps2xSeam12310Mesh(const void *key, const char *tex, const float *pos, const float *uv, size_t corners, int addrU,
                       int addrV, int filter, int kind, const uint8_t *rgba, int w, int h)
{
    if (off12310() || g_lines12310 >= kLines12310 || !pos || !uv || corners < 3)
        return;
    for (int i = 0; i < g_seenN12310; ++i)
        if (g_seen12310[i] == key)
            return;
    if (g_seenN12310 < kKeys12310)
        g_seen12310[g_seenN12310++] = key;
    const size_t tris = corners / 3;
    float u0 = 1e9f, u1 = -1e9f, v0 = 1e9f, v1 = -1e9f;
    for (size_t i = 0; i < corners; ++i)
    {
        const float u = uv[i * 2], v = uv[i * 2 + 1];
        u0 = u < u0 ? u : u0;
        u1 = u > u1 ? u : u1;
        v0 = v < v0 ? v : v0;
        v1 = v > v1 ? v : v1;
    }
    /* corners made unique by position (1/10 mm), with their own UVs kept per triangle */
    long near = 0, tjunc = 0, open = 0, uvSeam = 0, shared = 0;
    double worstGap = 0.0;
    if (tris <= kMaxTris12310)
    {
        Corner12310 *c = (Corner12310 *)malloc(corners * sizeof *c);
        if (c)
        {
            for (size_t i = 0; i < corners; ++i)
            {
                c[i].x = pos[i * 3];
                c[i].y = pos[i * 3 + 1];
                c[i].z = pos[i * 3 + 2];
                c[i].u = uv[i * 2];
                c[i].v = uv[i * 2 + 1];
            }
            const float same2 = 1e-4f * 1e-4f, near2 = 2e-3f * 2e-3f, on2 = 1e-3f * 1e-3f;
            /* corners that almost meet: closer than 2 mm, not the same point */
            for (size_t i = 0; i < corners; ++i)
                for (size_t j = i + 1; j < corners; ++j)
                {
                    const float d = d2_12310(&c[i], &c[j]);
                    if (d > same2 && d < near2)
                    {
                        ++near;
                        if (sqrt(d) > worstGap)
                            worstGap = sqrt(d);
                    }
                }
            /* each triangle edge: shared (same two points in another triangle) or open; shared with other UVs =
               a UV seam; an open edge with another corner on it = a T-junction */
            for (size_t t = 0; t < tris; ++t)
                for (int e = 0; e < 3; ++e)
                {
                    const Corner12310 *a = &c[t * 3 + e], *b = &c[t * 3 + (e + 1) % 3];
                    int found = 0, uvSame = 0;
                    for (size_t s = 0; s < tris && !found; ++s)
                    {
                        if (s == t)
                            continue;
                        for (int f = 0; f < 3; ++f)
                        {
                            const Corner12310 *p = &c[s * 3 + f], *q = &c[s * 3 + (f + 1) % 3];
                            if ((d2_12310(a, q) <= same2 && d2_12310(b, p) <= same2) || (d2_12310(a, p) <= same2 && d2_12310(b, q) <= same2))
                            {
                                const Corner12310 *pa = d2_12310(a, p) <= same2 ? p : q, *pb = pa == p ? q : p;
                                found = 1;
                                uvSame = fabsf(pa->u - a->u) < 1e-4f && fabsf(pa->v - a->v) < 1e-4f && fabsf(pb->u - b->u) < 1e-4f &&
                                         fabsf(pb->v - b->v) < 1e-4f;
                                break;
                            }
                        }
                    }
                    if (found)
                    {
                        ++shared;
                        if (!uvSame)
                            ++uvSeam;
                        continue;
                    }
                    ++open;
                    for (size_t k = 0; k < corners; ++k)
                    {
                        float at = 0.0f;
                        if (d2_12310(&c[k], a) <= same2 || d2_12310(&c[k], b) <= same2)
                            continue;
                        if (segD2_12310(&c[k], a, b, &at) < on2 && at > 0.01f && at < 0.99f)
                        {
                            ++tjunc;
                            break;
                        }
                    }
                }
            free(c);
            shared /= 2; /* (each shared edge seen from both sides) */
            uvSeam /= 2;
        }
    }
    /* the texture: alpha and its opposite edges */
    long a0 = 0, aPart = 0, aFull = 0;
    double edgeU = -1.0, edgeV = -1.0;
    if (rgba && w > 1 && h > 1)
    {
        for (int i = 0; i < w * h; ++i)
        {
            const int a = rgba[i * 4 + 3];
            a0 += a == 0;
            aPart += a > 0 && a < 255;
            aFull += a == 255;
        }
        double su = 0.0, sv = 0.0;
        for (int y = 0; y < h; ++y) /* left column against right column (where U repeats) */
            for (int k = 0; k < 4; ++k)
                su += abs((int)rgba[(y * w) * 4 + k] - (int)rgba[(y * w + w - 1) * 4 + k]);
        for (int x = 0; x < w; ++x) /* top row against bottom row (where V repeats) */
            for (int k = 0; k < 4; ++k)
                sv += abs((int)rgba[x * 4 + k] - (int)rgba[((h - 1) * w + x) * 4 + k]);
        edgeU = su / (h * 4.0);
        edgeV = sv / (w * 4.0);
        writeTga12310(tex, rgba, w, h);
    }
    ++g_lines12310;
    fprintf(stderr,
            "[seam] port 12310: '%s' %s mesh %zu tris; addressing u %d v %d, filter %d; UVs u %.3f..%.3f v %.3f..%.3f; "
            "corners within 2 mm but apart %ld (widest %.2f mm), open edges %ld with a corner on them (T-junctions) %ld, "
            "shared edges %ld of them UV seams %ld%s; texture %dx%d: clear %ld, part %ld, solid %ld texels, opposite edges "
            "differ by %.1f (left/right) and %.1f (top/bottom) of 255\n",
            tex, kind == 0 ? "level" : kind == 1 ? "model" : "see-through model", tris, addrU, addrV, filter, u0, u1, v0,
            v1, near, worstGap * 1000.0, open, tjunc, shared, uvSeam, tris > kMaxTris12310 ? " (too big: pairs not checked)" : "",
            w, h, a0, aPart, aFull, edgeU, edgeV);
}
