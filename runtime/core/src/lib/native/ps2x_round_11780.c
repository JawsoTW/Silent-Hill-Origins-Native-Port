/* port 11780: MODEL ROUNDING (see ps2x_round_11780.h). Plain C. */
#include "ps2x_round_11780.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static volatile int s_level11780 = 0; /* (read by the loading helper thread: a whole int, set from the menu) */

int ps2xRound11780Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11780_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11780: MODEL ROUNDING %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11780_OFF=1: never applied)" : "never applied (PS2X_11780_OFF=1)");
    }
    return v;
#endif
}

static const char *const kIni11780[kRound11780Count] = {"off", "low", "high"};
static const char *const kMenu11780[kRound11780Count] = {"OFF", "LOW", "HIGH"};

static int clampLevel11780(int level) { return level < 0 || level >= kRound11780Count ? 0 : level; }
int ps2xRound11780Level(void) { return s_level11780; }
const char *ps2xRound11780IniName(int level) { return kIni11780[clampLevel11780(level)]; }
const char *ps2xRound11780MenuName(int level) { return kMenu11780[clampLevel11780(level)]; }
int ps2xRound11780Wanted(void) { return s_level11780 > 0 && ps2xRound11780Available() ? s_level11780 : 0; }

void ps2xRound11780SetLevel(int level)
{
    int was = s_level11780;
    s_level11780 = clampLevel11780(level);
    if (was != s_level11780)
        fprintf(stderr, "[librw] port 11780: MODEL ROUNDING %s (models loaded from now on)\n", kMenu11780[s_level11780]);
}

int ps2xRound11780Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == '2' || t[0] == 'h' || t[0] == 'H')
        return kRound11780High;
    if (t[0] == '1' || t[0] == 'l' || t[0] == 'L')
        return kRound11780Low;
    return kRound11780Off;
}

void ps2xRound11780Free(Ps2xRound11780Out *o)
{
    int s;
    if (!o)
        return;
    free(o->pos);
    free(o->nrm);
    for (s = 0; s < PS2X_ROUND11780_MAX_UV; ++s)
        free(o->uv[s]);
    free(o->rgba);
    free(o->bones);
    free(o->weights);
    free(o->tris);
    free(o->mat);
    memset(o, 0, sizeof(*o));
}

/* ---- the welded data of one build: each vertex's place id (rep), its place's averaged normal (wn), hard (crease) */
typedef struct
{
    const Ps2xRound11780In *in;
    int *rep;
    float *wn;
    unsigned char *crease;
} Weld11780;

static float dot3(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

static void norm3(float *v)
{
    float l = dot3(v, v);
    if (l > 1e-20f)
    {
        l = 1.0f / sqrtf(l);
        v[0] *= l;
        v[1] *= l;
        v[2] *= l;
    }
}

static unsigned int hashPos11780(const float *p)
{
    unsigned int q[3];
    memcpy(q, p, sizeof(q));
    return (q[0] * 73856093u) ^ (q[1] * 19349663u) ^ (q[2] * 83492791u);
}

static int weld11780(Weld11780 *w)
{
    const Ps2xRound11780In *in = w->in;
    const int n = in->numVerts;
    unsigned int hsz = 1024u, h, i;
    int *hash;
    while (hsz < (unsigned int)n * 2u)
        hsz <<= 1;
    hash = (int *)malloc(hsz * sizeof(int));
    if (!hash)
        return 0;
    for (h = 0; h < hsz; ++h)
        hash[h] = -1;
    for (i = 0; i < (unsigned int)n; ++i)
    {
        const float *p = &in->pos[3 * i], *nn = &in->nrm[3 * i];
        float ni[3];
        ni[0] = nn[0];
        ni[1] = nn[1];
        ni[2] = nn[2];
        norm3(ni);
        for (h = hashPos11780(p) & (hsz - 1u);; h = (h + 1u) & (hsz - 1u))
        {
            const int j = hash[h];
            if (j < 0)
            {
                hash[h] = (int)i;
                w->rep[i] = (int)i;
                memcpy(&w->wn[3 * i], ni, sizeof(ni));
                w->crease[i] = 0;
                break;
            }
            if (memcmp(&in->pos[3 * j], p, 3 * sizeof(float)) == 0)
            {
                float nj[3];
                w->rep[i] = j;
                nj[0] = in->nrm[3 * j];
                nj[1] = in->nrm[3 * j + 1];
                nj[2] = in->nrm[3 * j + 2];
                norm3(nj);
                w->wn[3 * j] += ni[0];
                w->wn[3 * j + 1] += ni[1];
                w->wn[3 * j + 2] += ni[2];
                if (dot3(ni, nj) < 0.80f) /* a hard edge here: the edges through it stay straight */
                    w->crease[j] = 1;
                break;
            }
        }
    }
    for (i = 0; i < (unsigned int)n; ++i)
        if (w->rep[i] == (int)i)
            norm3(&w->wn[3 * i]);
    free(hash);
    return 1;
}

/* PN's edge control point near P1: (2 P1 + P2 - ((P2 - P1) . N1) N1) / 3 (straight: no normal term) */
static void ctrl11780(const float *P1, const float *N1, const float *P2, int straight, float *o)
{
    float d[3], k;
    int c;
    for (c = 0; c < 3; ++c)
        d[c] = P2[c] - P1[c];
    k = straight ? 0.0f : dot3(d, N1);
    for (c = 0; c < 3; ++c)
        o[c] = (2.0f * P1[c] + P2[c] - k * N1[c]) * (1.0f / 3.0f);
}

/* the point at t from vertex a to b along their edge, worked out from the lower place id so both sides agree */
static void edgePoint11780(const Weld11780 *w, int a, int b, float t, float *o)
{
    const Ps2xRound11780In *in = w->in;
    int ra = w->rep[a], rb = w->rep[b], straight, c;
    float b1[3], b2[3], s, u;
    if (ra > rb || (ra == rb && a > b))
    {
        int x = a;
        a = b;
        b = x;
        x = ra;
        ra = rb;
        rb = x;
        t = 1.0f - t;
    }
    straight = w->crease[ra] | w->crease[rb];
    ctrl11780(&in->pos[3 * ra], &w->wn[3 * ra], &in->pos[3 * rb], straight, b1);
    ctrl11780(&in->pos[3 * rb], &w->wn[3 * rb], &in->pos[3 * ra], straight, b2);
    s = 1.0f - t;
    u = t;
    for (c = 0; c < 3; ++c)
        o[c] = s * s * s * in->pos[3 * ra + c] + u * u * u * in->pos[3 * rb + c] + 3.0f * s * s * u * b1[c] + 3.0f * s * u * u * b2[c];
}

/* the patch inside the triangle at weights (w0, w1, w2) on its corners */
static void insidePoint11780(const Weld11780 *w, const int *v, const float *bw, float *o)
{
    const Ps2xRound11780In *in = w->in;
    float cp[6][3], E[3] = {0, 0, 0}, V[3], b111[3];
    const float *P[3];
    int i, c, r[3];
    for (i = 0; i < 3; ++i)
    {
        r[i] = w->rep[v[i]];
        P[i] = &in->pos[3 * r[i]];
    }
    for (i = 0; i < 3; ++i)
    {
        const int j = (i + 1) % 3, straight = w->crease[r[i]] | w->crease[r[j]];
        ctrl11780(P[i], &w->wn[3 * r[i]], P[j], straight, cp[2 * i]);     /* b(i i j) */
        ctrl11780(P[j], &w->wn[3 * r[j]], P[i], straight, cp[2 * i + 1]); /* b(i j j) */
    }
    for (i = 0; i < 6; ++i)
        for (c = 0; c < 3; ++c)
            E[c] += cp[i][c] * (1.0f / 6.0f);
    for (c = 0; c < 3; ++c)
    {
        V[c] = (P[0][c] + P[1][c] + P[2][c]) * (1.0f / 3.0f);
        b111[c] = E[c] + (E[c] - V[c]) * 0.5f;
    }
    {
        const float a = bw[0], b = bw[1], g = bw[2];
        for (c = 0; c < 3; ++c)
            o[c] = a * a * a * P[0][c] + b * b * b * P[1][c] + g * g * g * P[2][c] +
                   3.0f * a * a * b * cp[0][c] + 3.0f * a * b * b * cp[1][c] +
                   3.0f * b * b * g * cp[2][c] + 3.0f * b * g * g * cp[3][c] +
                   3.0f * g * g * a * cp[4][c] + 3.0f * g * a * a * cp[5][c] + 6.0f * a * b * g * b111[c];
    }
}

/* a new vertex's other parts, blended from the triangle's corners v[] by bw[]: normal, uv, colour, bones */
static void blend11780(const Ps2xRound11780In *in, Ps2xRound11780Out *o, int dst, const int *v, const float *bw)
{
    int c, s, k;
    float n[3] = {0, 0, 0};
    for (k = 0; k < 3; ++k)
        for (c = 0; c < 3; ++c)
            n[c] += in->nrm[3 * v[k] + c] * bw[k];
    norm3(n);
    memcpy(&o->nrm[3 * dst], n, sizeof(n));
    for (s = 0; s < in->numUv; ++s)
        for (c = 0; c < 2; ++c)
            o->uv[s][2 * dst + c] = in->uv[s][2 * v[0] + c] * bw[0] + in->uv[s][2 * v[1] + c] * bw[1] + in->uv[s][2 * v[2] + c] * bw[2];
    if (in->rgba)
        for (c = 0; c < 4; ++c)
        {
            const float x = in->rgba[4 * v[0] + c] * bw[0] + in->rgba[4 * v[1] + c] * bw[1] + in->rgba[4 * v[2] + c] * bw[2];
            o->rgba[4 * dst + c] = (unsigned char)(x < 0.0f ? 0 : x > 255.0f ? 255 : (int)(x + 0.5f));
        }
    if (in->bones && in->weights)
    {
        /* the corners' bones summed by bone, the 4 heaviest kept, made to add up to 1 */
        unsigned char bone[12];
        float wt[12], sum = 0.0f;
        int nb = 0, i, j;
        for (k = 0; k < 3; ++k)
            for (i = 0; i < 4; ++i)
            {
                const float x = in->weights[4 * v[k] + i] * bw[k];
                const unsigned char b = in->bones[4 * v[k] + i];
                if (x <= 0.0f)
                    continue;
                for (j = 0; j < nb && bone[j] != b; ++j)
                    ;
                if (j == nb)
                {
                    bone[nb] = b;
                    wt[nb++] = 0.0f;
                }
                wt[j] += x;
            }
        for (i = 0; i < nb; ++i) /* heaviest first */
            for (j = i + 1; j < nb; ++j)
                if (wt[j] > wt[i])
                {
                    const float tw = wt[i];
                    const unsigned char tb = bone[i];
                    wt[i] = wt[j];
                    bone[i] = bone[j];
                    wt[j] = tw;
                    bone[j] = tb;
                }
        if (nb > 4)
            nb = 4;
        for (i = 0; i < nb; ++i)
            sum += wt[i];
        for (i = 0; i < 4; ++i)
        {
            o->bones[4 * dst + i] = i < nb ? bone[i] : 0;
            o->weights[4 * dst + i] = i < nb && sum > 0.0f ? wt[i] / sum : 0.0f;
        }
        if (nb == 0) /* (no weight at all: as the first corner) */
        {
            memcpy(&o->bones[4 * dst], &in->bones[4 * v[0]], 4);
            memcpy(&o->weights[4 * dst], &in->weights[4 * v[0]], 4 * sizeof(float));
        }
    }
}

/* ---- the edges' shared new vertices: key (lower vertex, higher vertex) -> the first of its N - 1 new ones */
typedef struct
{
    unsigned int key; /* lo * 65536 + hi, + 1 (0 = empty) */
    int first;
} Edge11780;

static int edgeFind11780(Edge11780 *tab, unsigned int mask, int lo, int hi, int *made, int *next, int per)
{
    const unsigned int key = ((unsigned int)lo << 16 | (unsigned int)hi) + 1u;
    unsigned int h = (key * 2654435761u) & mask;
    for (;; h = (h + 1u) & mask)
    {
        if (tab[h].key == key)
        {
            *made = 0;
            return tab[h].first;
        }
        if (tab[h].key == 0u)
        {
            tab[h].key = key;
            tab[h].first = *next;
            *next += per;
            *made = 1;
            return tab[h].first;
        }
    }
}

int ps2xRound11780Build(const Ps2xRound11780In *in, int level, Ps2xRound11780Out *o)
{
    const int N = level >= kRound11780High ? 3 : 2; /* segments a side: 1 -> N * N triangles */
    const int per = N - 1, inside = (N - 1) * (N - 2) / 2;
    Weld11780 w;
    Edge11780 *edges = NULL;
    unsigned int emask = 0u;
    int nv, nt, t, s, ok = 0, next;
    long long maxVerts;
    memset(o, 0, sizeof(*o));
    memset(&w, 0, sizeof(w));
    if (!in || !in->pos || !in->nrm || !in->tris || in->numVerts < 3 || in->numTris < 1 || in->numUv < 0 ||
        in->numUv > PS2X_ROUND11780_MAX_UV || level <= 0)
        return 0;
    for (t = 0; t < 3 * in->numTris; ++t)
        if (in->tris[t] >= in->numVerts)
            return 0;
    /* new vertices: at most 3 edges' worth a triangle (shared ones fewer) and the insides */
    maxVerts = (long long)in->numVerts + (long long)in->numTris * (3 * per + inside);
    nt = in->numTris * N * N;
    w.in = in;
    w.rep = (int *)malloc(sizeof(int) * (size_t)in->numVerts);
    w.wn = (float *)malloc(sizeof(float) * 3u * (size_t)in->numVerts);
    w.crease = (unsigned char *)malloc((size_t)in->numVerts);
    {
        unsigned int esz = 1024u;
        while (esz < (unsigned int)in->numTris * 4u)
            esz <<= 1;
        emask = esz - 1u;
        edges = (Edge11780 *)calloc(esz, sizeof(Edge11780));
    }
    if (!w.rep || !w.wn || !w.crease || !edges || !weld11780(&w))
        goto done;
    /* count the real total first (shared edges once) */
    next = in->numVerts;
    for (t = 0; t < in->numTris; ++t)
    {
        int e, made;
        for (e = 0; e < 3; ++e)
        {
            int a = in->tris[3 * t + e], b = in->tris[3 * t + (e + 1) % 3];
            if (a > b)
            {
                const int x = a;
                a = b;
                b = x;
            }
            (void)edgeFind11780(edges, emask, a, b, &made, &next, per);
        }
        next += inside;
    }
    nv = next;
    if (nv > 65535 || nv > maxVerts || nt > 0x7FFFFFF)
    {
        static int said = 0;
        if (said++ < 10)
            fprintf(stderr, "[librw] port 11780: a model of %d vertices left as it is (rounded it would need %d)\n", in->numVerts, nv);
        goto done;
    }
    memset(edges, 0, sizeof(Edge11780) * (emask + 1u));
    o->numVerts = nv;
    o->numTris = nt;
    o->numUv = in->numUv;
    o->pos = (float *)malloc(sizeof(float) * 3u * (size_t)nv);
    o->nrm = (float *)malloc(sizeof(float) * 3u * (size_t)nv);
    for (s = 0; s < in->numUv; ++s)
        o->uv[s] = (float *)malloc(sizeof(float) * 2u * (size_t)nv);
    if (in->rgba)
        o->rgba = (unsigned char *)malloc(4u * (size_t)nv);
    if (in->bones && in->weights)
    {
        o->bones = (unsigned char *)malloc(4u * (size_t)nv);
        o->weights = (float *)malloc(sizeof(float) * 4u * (size_t)nv);
    }
    o->tris = (unsigned short *)malloc(sizeof(unsigned short) * 3u * (size_t)nt);
    o->mat = (unsigned short *)malloc(sizeof(unsigned short) * (size_t)nt);
    if (!o->pos || !o->nrm || (in->rgba && !o->rgba) || (in->bones && in->weights && (!o->bones || !o->weights)) || !o->tris || !o->mat)
        goto done;
    for (s = 0; s < in->numUv; ++s)
        if (!o->uv[s])
            goto done;
    /* the old vertices stay as they were (the first numVerts) */
    memcpy(o->pos, in->pos, sizeof(float) * 3u * (size_t)in->numVerts);
    memcpy(o->nrm, in->nrm, sizeof(float) * 3u * (size_t)in->numVerts);
    for (s = 0; s < in->numUv; ++s)
        memcpy(o->uv[s], in->uv[s], sizeof(float) * 2u * (size_t)in->numVerts);
    if (o->rgba)
        memcpy(o->rgba, in->rgba, 4u * (size_t)in->numVerts);
    if (o->bones)
    {
        memcpy(o->bones, in->bones, 4u * (size_t)in->numVerts);
        memcpy(o->weights, in->weights, sizeof(float) * 4u * (size_t)in->numVerts);
    }
    next = in->numVerts;
    for (t = 0; t < in->numTris; ++t)
    {
        const int v[3] = {in->tris[3 * t], in->tris[3 * t + 1], in->tris[3 * t + 2]};
        int id[4][4]; /* grid (i, j) -> vertex; i + j + k = N, i the weight on v[0] in N ths, j on v[1] */
        int i, j, e, n = 0;
        for (i = 0; i <= N; ++i)
            for (j = 0; j <= N - i; ++j)
                id[i][j] = -1;
        id[N][0] = v[0];
        id[0][N] = v[1];
        id[0][0] = v[2];
        for (e = 0; e < 3; ++e) /* the edges: v0-v1 (k = 0), v1-v2 (i = 0), v2-v0 (j = 0) */
        {
            const int a = v[e], b = v[(e + 1) % 3], lo = a < b ? a : b, hi = a < b ? b : a;
            int made, q;
            const int first = edgeFind11780(edges, emask, lo, hi, &made, &next, per);
            for (q = 1; q < N; ++q) /* the q-th point from lo */
            {
                const int vid = first + q - 1;
                const float tq = (float)q / (float)N; /* from lo toward hi */
                const float ta = lo == a ? tq : 1.0f - tq; /* from a toward b */
                if (made)
                {
                    const int c3[3] = {a, b, a};
                    const float bw[3] = {1.0f - ta, ta, 0.0f};
                    edgePoint11780(&w, a, b, ta, &o->pos[3 * vid]);
                    blend11780(in, o, vid, c3, bw);
                }
                /* its place on this triangle's grid */
                {
                    const int steps = (int)(ta * (float)N + 0.5f); /* N ths toward b */
                    if (e == 0)
                        id[N - steps][steps] = vid;
                    else if (e == 1)
                        id[0][N - steps] = vid;
                    else
                        id[steps][0] = vid;
                }
            }
        }
        for (i = 1; i < N; ++i) /* inside: i, j, k all > 0 */
            for (j = 1; j < N - i; ++j)
            {
                const float bw[3] = {(float)i / (float)N, (float)j / (float)N, (float)(N - i - j) / (float)N};
                const int vid = next++;
                insidePoint11780(&w, v, bw, &o->pos[3 * vid]);
                blend11780(in, o, vid, v, bw);
                id[i][j] = vid;
            }
        /* the small triangles, wound as the big one (v0, v1, v2) */
        for (i = 0; i < N; ++i)
            for (j = 0; j < N - i; ++j) /* up: (i+1, j) (i, j+1) (i, j) with i + j + k = N - 1 */
            {
                unsigned short *d = &o->tris[3 * ((size_t)t * N * N + n)];
                d[0] = (unsigned short)id[i + 1][j];
                d[1] = (unsigned short)id[i][j + 1];
                d[2] = (unsigned short)id[i][j];
                o->mat[(size_t)t * N * N + n] = in->mat ? in->mat[t] : 0;
                ++n;
            }
        for (i = 0; i < N - 1; ++i)
            for (j = 0; j < N - 1 - i; ++j) /* down: (i, j+1) (i+1, j) (i+1, j+1) with i + j + k = N - 2 */
            {
                unsigned short *d = &o->tris[3 * ((size_t)t * N * N + n)];
                d[0] = (unsigned short)id[i][j + 1];
                d[1] = (unsigned short)id[i + 1][j];
                d[2] = (unsigned short)id[i + 1][j + 1];
                o->mat[(size_t)t * N * N + n] = in->mat ? in->mat[t] : 0;
                ++n;
            }
    }
    ok = next == nv;
done:
    free(w.rep);
    free(w.wn);
    free(w.crease);
    free(edges);
    if (!ok)
        ps2xRound11780Free(o);
    return ok;
}
