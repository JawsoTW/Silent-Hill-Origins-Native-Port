/* port 10108: a mirror drawn as a window into the rest of the room. See ps2x_mirror_10108.h */
#include "ps2x_mirror_10108.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOTS10108 8
#define MAX_PLANES10108 16
#define MAX_GLASS_PTS10108 8192
#define MIN_PAIRS10108 6

typedef struct
{
    uint64_t world;
    int looked;          /* Build ran for world */
    int have;            /* a mirror was found */
    float n[3], d, eps;  /* the glass's plane: n . x = d */
    size_t count;
    uint8_t *twin;       /* per mesh: one of a mirrored pair */
    float *box;          /* per mesh: min x y z, max x y z */
    float *glass;        /* the glass's corners */
    size_t glassPts;
    size_t pairs;
    /* this picture */
    int active;          /* a mirror, the camera off its plane */
    float side;          /* +1 / -1: the camera's side of the plane */
    float clip[16];
    int rectFull, rectEmpty;
    float rect[4];       /* the glass on the screen: min x, min y, max x, max y (-1..1) */
    /* the log's */
    unsigned long long pictures, skipped, later, models;
} Slot10108;

static int s_on = -1;
static Slot10108 s_slot[SLOTS10108];
static long long s_at = 0;

int ps2xMirror10108On(void)
{
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_10108_OFF");
        s_on = (e && e[0] && e[0] != '0') ? 0 : 1;
        fprintf(stderr, "[librw draw] port 10108: a mirror's reflected half drawn only where it shows through the glass %s\n",
                s_on ? "(on)" : "(off: PS2X_10108_OFF=1, all of it as before)");
    }
    return s_on;
}

uint64_t ps2xMirror10108Hash(const char *s, size_t n)
{
    uint64_t h = 1469598103934665603ull;
    size_t i;
    for (i = 0; s && i < n; ++i)
    {
        h ^= (uint8_t)s[i];
        h *= 1099511628211ull;
    }
    return h;
}

static Slot10108 *slotOf(int slot) { return slot >= 0 && slot < SLOTS10108 ? &s_slot[slot] : NULL; }

int ps2xMirror10108Known(int slot, uint64_t world)
{
    Slot10108 *s = slotOf(slot);
    return s && s->looked && s->world == world;
}

typedef struct
{
    float c[3];
    float diag;
    uint64_t key;
    uint32_t verts;
    size_t idx;
} Info10108;

static int byKey(const void *a, const void *b)
{
    const Info10108 *x = (const Info10108 *)a, *y = (const Info10108 *)b;
    if (x->key != y->key)
        return x->key < y->key ? -1 : 1;
    if (x->verts != y->verts)
        return x->verts < y->verts ? -1 : 1;
    return x->idx < y->idx ? -1 : (x->idx > y->idx ? 1 : 0);
}

/* the plane of a flat mesh (area-weighted normal of its triangles); 0 when it isn't flat */
static int flatPlane(const Ps2xMirrorMeshIn10108 *m, const float *box, float n[3], float *d, float *eps)
{
    double nx = 0, ny = 0, nz = 0, l;
    uint32_t t, i;
    float diag, maxOff = 0.0f;
    if (!m->pos || m->verts < 3u)
        return 0;
    for (t = 0; t + 2u < m->verts; t += 3u)
    {
        const float *a = m->pos + 3u * t, *b = a + 3, *c = a + 6;
        const double ux = b[0] - a[0], uy = b[1] - a[1], uz = b[2] - a[2];
        const double vx = c[0] - a[0], vy = c[1] - a[1], vz = c[2] - a[2];
        double cx = uy * vz - uz * vy, cy = uz * vx - ux * vz, cz = ux * vy - uy * vx;
        if (nx * cx + ny * cy + nz * cz < 0.0) /* (either winding: the glass may be two-sided) */
        {
            cx = -cx;
            cy = -cy;
            cz = -cz;
        }
        nx += cx;
        ny += cy;
        nz += cz;
    }
    l = sqrt(nx * nx + ny * ny + nz * nz);
    if (l < 1e-12)
        return 0;
    n[0] = (float)(nx / l);
    n[1] = (float)(ny / l);
    n[2] = (float)(nz / l);
    *d = n[0] * m->pos[0] + n[1] * m->pos[1] + n[2] * m->pos[2];
    diag = sqrtf((box[3] - box[0]) * (box[3] - box[0]) + (box[4] - box[1]) * (box[4] - box[1]) + (box[5] - box[2]) * (box[5] - box[2]));
    *eps = diag * 0.003f > 0.01f ? diag * 0.003f : 0.01f;
    for (i = 0; i < m->verts; ++i)
    {
        const float *p = m->pos + 3u * i;
        const float off = fabsf(n[0] * p[0] + n[1] * p[1] + n[2] * p[2] - *d);
        if (off > maxOff)
            maxOff = off;
    }
    return maxOff <= *eps;
}

/* mirrored pairs across n . x = d: counted, and marked in twin when twin isn't null */
static size_t pairsAcross(const Info10108 *info, size_t count, const uint8_t *isGlass, const float n[3], float d, float eps, uint8_t *twin)
{
    size_t pairs = 0, i = 0;
    while (i < count)
    {
        size_t j = i, a, b;
        while (j < count && info[j].key == info[i].key && info[j].verts == info[i].verts)
            ++j;
        for (a = i; a < j; ++a)
        {
            const Info10108 *x = &info[a];
            const float s = n[0] * x->c[0] + n[1] * x->c[1] + n[2] * x->c[2] - d;
            float r[3];
            if (isGlass[x->idx] || s <= eps) /* (each pair once: from its member on the plane's + side) */
                continue;
            r[0] = x->c[0] - 2.0f * s * n[0];
            r[1] = x->c[1] - 2.0f * s * n[1];
            r[2] = x->c[2] - 2.0f * s * n[2];
            for (b = i; b < j; ++b)
            {
                const Info10108 *y = &info[b];
                const float tol = 0.01f + 0.002f * x->diag;
                const float dx = y->c[0] - r[0], dy = y->c[1] - r[1], dz = y->c[2] - r[2];
                if (b == a || isGlass[y->idx] || fabsf(y->diag - x->diag) > tol * 4.0f)
                    continue;
                if (dx * dx + dy * dy + dz * dz <= tol * tol)
                {
                    ++pairs;
                    if (twin)
                    {
                        twin[x->idx] = 1;
                        twin[y->idx] = 1;
                    }
                    break;
                }
            }
        }
        i = j;
    }
    return pairs;
}

int ps2xMirror10108Build(int slot, uint64_t world, const Ps2xMirrorMeshIn10108 *in, size_t count)
{
    Slot10108 *s = slotOf(slot);
    Info10108 *info;
    uint8_t *isGlass;
    float planes[MAX_PLANES10108][5]; /* n, d, eps */
    size_t planeCount = 0, i, best = 0, bestPairs = 0;
    if (!s)
        return 0;
    free(s->twin);
    free(s->box);
    free(s->glass);
    memset(s, 0, sizeof *s);
    s->world = world;
    s->looked = 1;
    if (!ps2xMirror10108On() || !in || count == 0)
        return 0;
    s->count = count;
    s->twin = (uint8_t *)calloc(count, 1);
    s->box = (float *)malloc(count * 6u * sizeof(float));
    info = (Info10108 *)malloc(count * sizeof(Info10108));
    isGlass = (uint8_t *)calloc(count, 1);
    if (!s->twin || !s->box || !info || !isGlass)
    {
        free(info);
        free(isGlass);
        s->count = 0;
        return 0;
    }
    for (i = 0; i < count; ++i)
    {
        const Ps2xMirrorMeshIn10108 *m = &in[i];
        float *b = s->box + 6u * i;
        double cx = 0, cy = 0, cz = 0;
        uint32_t v;
        b[0] = b[1] = b[2] = 3.0e38f;
        b[3] = b[4] = b[5] = -3.0e38f;
        for (v = 0; m->pos && v < m->verts; ++v)
        {
            const float *p = m->pos + 3u * v;
            int k;
            for (k = 0; k < 3; ++k)
            {
                if (p[k] < b[k])
                    b[k] = p[k];
                if (p[k] > b[3 + k])
                    b[3 + k] = p[k];
            }
            cx += p[0];
            cy += p[1];
            cz += p[2];
        }
        info[i].idx = i;
        info[i].key = m->key;
        info[i].verts = m->verts;
        if (m->verts && m->pos)
        {
            info[i].c[0] = (float)(cx / m->verts);
            info[i].c[1] = (float)(cy / m->verts);
            info[i].c[2] = (float)(cz / m->verts);
            info[i].diag = sqrtf((b[3] - b[0]) * (b[3] - b[0]) + (b[4] - b[1]) * (b[4] - b[1]) + (b[5] - b[2]) * (b[5] - b[2]));
        }
        else
        {
            info[i].c[0] = info[i].c[1] = info[i].c[2] = 0.0f;
            info[i].diag = 0.0f;
            info[i].verts = 0; /* (never a twin) */
        }
        if (m->glass && m->verts >= 3u)
        {
            float n[3], d, eps;
            if (flatPlane(m, b, n, &d, &eps))
            {
                size_t p;
                int same = 0;
                isGlass[i] = 1;
                if (n[0] + n[1] + n[2] < 0.0f || (n[0] + n[1] + n[2] == 0.0f && n[0] < 0.0f)) /* (one way round) */
                {
                    n[0] = -n[0];
                    n[1] = -n[1];
                    n[2] = -n[2];
                    d = -d;
                }
                for (p = 0; p < planeCount && !same; ++p)
                    same = n[0] * planes[p][0] + n[1] * planes[p][1] + n[2] * planes[p][2] > 0.9995f && fabsf(d - planes[p][3]) < 0.05f;
                if (!same && planeCount < MAX_PLANES10108)
                {
                    planes[planeCount][0] = n[0];
                    planes[planeCount][1] = n[1];
                    planes[planeCount][2] = n[2];
                    planes[planeCount][3] = d;
                    planes[planeCount][4] = eps;
                    ++planeCount;
                }
            }
        }
    }
    qsort(info, count, sizeof(Info10108), byKey);
    for (i = 0; i < planeCount; ++i)
    {
        const size_t pairs = pairsAcross(info, count, isGlass, planes[i], planes[i][3], planes[i][4], NULL);
        if (pairs > bestPairs)
        {
            bestPairs = pairs;
            best = i;
        }
    }
    if (bestPairs >= MIN_PAIRS10108)
    {
        const float *pl = planes[best];
        s->have = 1;
        s->n[0] = pl[0];
        s->n[1] = pl[1];
        s->n[2] = pl[2];
        s->d = pl[3];
        s->eps = pl[4] > 0.02f ? pl[4] : 0.02f;
        s->pairs = pairsAcross(info, count, isGlass, pl, pl[3], pl[4], s->twin);
        /* the glass: every flat see-through mesh on that plane */
        s->glass = (float *)malloc(MAX_GLASS_PTS10108 * 3u * sizeof(float));
        for (i = 0; s->glass && i < count; ++i)
        {
            float n[3], d, eps;
            const Ps2xMirrorMeshIn10108 *m = &in[i];
            uint32_t v;
            if (!isGlass[i] || !flatPlane(m, s->box + 6u * i, n, &d, &eps))
                continue;
            if (fabsf(n[0] * pl[0] + n[1] * pl[1] + n[2] * pl[2]) < 0.9995f)
                continue;
            if (fabsf(pl[0] * m->pos[0] + pl[1] * m->pos[1] + pl[2] * m->pos[2] - pl[3]) > 0.05f)
                continue;
            s->twin[i] = 0; /* (the glass itself is drawn as before) */
            for (v = 0; v < m->verts && s->glassPts < MAX_GLASS_PTS10108; ++v)
            {
                memcpy(s->glass + 3u * s->glassPts, m->pos + 3u * v, 3u * sizeof(float));
                ++s->glassPts;
            }
        }
        if (s->glassPts == 0u)
            s->have = 0;
    }
    fprintf(stderr, "[librw draw] port 10108: %s level %016llx: %zu meshes, %zu flat see-through planes; %s",
            slot == 7 ? "light picture's" : "drawn", (unsigned long long)world, count, planeCount,
            s->have ? "" : "no mirror\n");
    if (s->have)
        fprintf(stderr, "a mirror at %.3f %.3f %.3f . x = %.3f: %zu mirrored pairs, glass %zu corners\n", s->n[0], s->n[1], s->n[2],
                s->d, s->pairs, s->glassPts);
    free(info);
    free(isGlass);
    return s->have;
}

static void project(const float *M, const float p[3], float out[4])
{
    int r;
    for (r = 0; r < 4; ++r)
        out[r] = M[r] * p[0] + M[4 + r] * p[1] + M[8 + r] * p[2] + M[12 + r];
}

void ps2xMirror10108View(int slot, const float clip[16], const float cam[3])
{
    Slot10108 *s = slotOf(slot);
    size_t i;
    float side;
    if (!s)
        return;
    s->active = 0;
    if (!s->have || !clip || !cam || !ps2xMirror10108On())
        return;
    side = s->n[0] * cam[0] + s->n[1] * cam[1] + s->n[2] * cam[2] - s->d;
    if (fabsf(side) < s->eps)
        return;
    s->side = side > 0.0f ? 1.0f : -1.0f;
    memcpy(s->clip, clip, sizeof s->clip);
    s->rectFull = 0;
    s->rect[0] = s->rect[1] = 3.0e38f;
    s->rect[2] = s->rect[3] = -3.0e38f;
    for (i = 0; i < s->glassPts && !s->rectFull; ++i)
    {
        float c[4];
        project(clip, s->glass + 3u * i, c);
        if (c[3] <= 1e-5f)
            s->rectFull = 1; /* (the glass reaches behind the camera: no box on the screen) */
        else
        {
            const float x = c[0] / c[3], y = c[1] / c[3];
            if (x < s->rect[0]) s->rect[0] = x;
            if (y < s->rect[1]) s->rect[1] = y;
            if (x > s->rect[2]) s->rect[2] = x;
            if (y > s->rect[3]) s->rect[3] = y;
        }
    }
    /* (a little wider: the edges' rounding) */
    s->rect[0] -= 0.01f;
    s->rect[1] -= 0.01f;
    s->rect[2] += 0.01f;
    s->rect[3] += 0.01f;
    s->rectEmpty = !s->rectFull && (s->rect[2] < -1.0f || s->rect[0] > 1.0f || s->rect[3] < -1.0f || s->rect[1] > 1.0f);
    s->active = 1;
    ++s->pictures;
}

/* 0 not wholly through the glass, 1 through it and can't be seen, 2 through it and may be seen */
static int boxThrough(Slot10108 *s, const float *b)
{
    int k;
    float r[4] = {3.0e38f, 3.0e38f, -3.0e38f, -3.0e38f};
    for (k = 0; k < 8; ++k)
    {
        const float p[3] = {b[(k & 1) ? 3 : 0], b[(k & 2) ? 4 : 1], b[(k & 4) ? 5 : 2]};
        if ((s->n[0] * p[0] + s->n[1] * p[1] + s->n[2] * p[2] - s->d) * s->side > -s->eps)
            return 0; /* (a corner on the camera's side, or on the plane) */
    }
    if (s->rectFull)
        return 2;
    if (s->rectEmpty)
        return 1;
    for (k = 0; k < 8; ++k)
    {
        const float p[3] = {b[(k & 1) ? 3 : 0], b[(k & 2) ? 4 : 1], b[(k & 4) ? 5 : 2]};
        float c[4];
        project(s->clip, p, c);
        if (c[3] <= 1e-5f)
            return 2;
        {
            const float x = c[0] / c[3], y = c[1] / c[3];
            if (x < r[0]) r[0] = x;
            if (y < r[1]) r[1] = y;
            if (x > r[2]) r[2] = x;
            if (y > r[3]) r[3] = y;
        }
    }
    return (r[2] < s->rect[0] || r[0] > s->rect[2] || r[3] < s->rect[1] || r[1] > s->rect[3]) ? 1 : 2;
}

int ps2xMirror10108Mesh(int slot, size_t i)
{
    Slot10108 *s = slotOf(slot);
    int r;
    if (!s || !s->active || i >= s->count || !s->twin[i])
        return 0;
    r = boxThrough(s, s->box + 6u * i);
    if (r == 1)
        ++s->skipped;
    else if (r == 2)
        ++s->later;
    return r;
}

int ps2xMirror10108Box(int slot, const float box[6])
{
    Slot10108 *s = slotOf(slot);
    if (!s || !s->active || !box)
        return 0;
    if (boxThrough(s, box) == 1)
    {
        ++s->models;
        return 1;
    }
    return 0;
}

void ps2xMirror10108Log(long long nowMs)
{
    int i;
    if (s_on != 1)
        return;
    if (s_at == 0)
    {
        s_at = nowMs;
        return;
    }
    if (nowMs - s_at < 30000)
        return;
    s_at = nowMs;
    for (i = 0; i < SLOTS10108; ++i)
    {
        Slot10108 *s = &s_slot[i];
        if (s->pictures == 0)
            continue;
        fprintf(stderr, "[librw draw] port 10108: last 30 s, %s: %llu pictures with a mirror; a picture: %.1f reflected meshes left out, "
                        "%.1f drawn after the real side, %.1f reflection models left out\n",
                i == 7 ? "light picture" : "drawn level", s->pictures, (double)s->skipped / (double)s->pictures,
                (double)s->later / (double)s->pictures, (double)s->models / (double)s->pictures);
        s->pictures = s->skipped = s->later = s->models = 0;
    }
}

int ps2xMirror10108BoxAny(const float box[6])
{
    int i;
    for (i = 0; i < 7; ++i)
        if (ps2xMirror10108Box(i, box))
            return 1;
    return 0;
}
