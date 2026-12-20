/* port 10808: THE BURNING HOUSE FLOOR'S SEAMS, STILL THERE AFTER 10801 (12-19: "it's not big seams but they're
 * noticeable"; he chose welding the edges, no floor under the planks, as the floor breaks in the cutscene).
 *
 * Why 10801 left them (checked on the discs' data, asset-index/checks/FLOOR_GAPS_DH.md): the floor that gives way is
 * not one model but 21 (dh_2_shrine: one RpAtomic per plank, 1-9 triangles each; dh_1_hallway's piece 8, dh_1_room's
 * 7). The game draws each on its own, so 4406's bake and 10801's fit saw one plank at a time: a plank never saw the
 * planks next to it, so the cracks BETWEEN planks (1-12 mm, most of them) were never joined, and every edge of a lone
 * plank counted as outline. And even with the whole floor at once, 19 corners sit in the middle of a neighbour's edge
 * (a "T-junction"): the two sides cover the same line on paper, but the graphics card fills them with different
 * rounding, so a thin line of pixels shows the dark under the floor and twinkles as the camera moves.
 *
 * Now (ps2x_librw_draw.cpp seam10801/10808): the whole group of pieces next to each other with the same texture is
 * fitted at once (10801's fit), then here: corners under 2 mm apart become exactly one point, a corner within moveTol of another triangle's edge is moved onto it, and every
 * triangle with a corner (the group's or the level's) on one of its edges is split there, so each edge meets its
 * neighbour corner to corner. The pieces keep their own triangles (split), so they still break apart as the game moves
 * them in the cutscene. Plain C; buffers from malloc, once per piece where it rests.
 */
#include "ps2x_weld_10808.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define WELD_SAME 0.0005f /* 0.5 mm: the same point (as 10801) */
#define WELD_MERGE 0.002f /* 2 mm: corners this close become one point (planks are cm wide; 10801 joins up to 12 mm) */

static float dot3(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static void sub3(const float *a, const float *b, float *o)
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}
static int same3(const float *a, const float *b)
{
    return fabsf(a[0] - b[0]) < WELD_SAME && fabsf(a[1] - b[1]) < WELD_SAME && fabsf(a[2] - b[2]) < WELD_SAME;
}

/* where p falls on segment a-b: t along it (0..1) and the distance from it; 0 when the segment is too short */
static int onSeg(const float *p, const float *a, const float *b, float *t, float *dist, float *foot)
{
    float ab[3], ap[3];
    sub3(b, a, ab);
    sub3(p, a, ap);
    const float L2 = dot3(ab, ab);
    if (L2 < 1e-8f)
        return 0;
    const float u = dot3(ap, ab) / L2;
    float d[3];
    for (int k = 0; k < 3; ++k)
    {
        foot[k] = a[k] + ab[k] * u;
        d[k] = p[k] - foot[k];
    }
    *t = u;
    *dist = sqrtf(dot3(d, d));
    return 1;
}

/* weights of p over triangle a b c (p in its plane or near it) */
static void bary3(const float *p, const float *a, const float *b, const float *c, float *w)
{
    float v0[3], v1[3], v2[3];
    sub3(b, a, v0);
    sub3(c, a, v1);
    sub3(p, a, v2);
    const float d00 = dot3(v0, v0), d01 = dot3(v0, v1), d11 = dot3(v1, v1), d20 = dot3(v2, v0), d21 = dot3(v2, v1);
    const float den = d00 * d11 - d01 * d01;
    if (fabsf(den) < 1e-14f)
    {
        w[0] = 1.0f;
        w[1] = w[2] = 0.0f;
        return;
    }
    w[1] = (d11 * d20 - d01 * d21) / den;
    w[2] = (d00 * d21 - d01 * d20) / den;
    w[0] = 1.0f - w[1] - w[2];
}

/* 1. corners just off another group triangle's edge (not at its ends) moved onto it; all corners at that same point
      move together. A few passes, as a move can bring a corner near another edge. Returns corners moved. */
static int moveOntoEdges(float *pw, size_t n, float moveTol, float onTol)
{
    int moved = 0;
    for (int pass = 0; pass < 3; ++pass)
    {
        int movedNow = 0;
        for (size_t v = 0; v < n; ++v)
        {
            const size_t vt = v / 3u;
            float best = moveTol, bestFoot[3] = {0, 0, 0};
            int found = 0;
            for (size_t t = 0; t + 2 < n; t += 3)
            {
                if (t / 3u == vt)
                    continue;
                for (int e = 0; e < 3; ++e)
                {
                    const float *a = pw + 3 * (t + (size_t)e), *b = pw + 3 * (t + (size_t)((e + 1) % 3));
                    if (same3(pw + 3 * v, a) || same3(pw + 3 * v, b))
                        continue;
                    float u, d, foot[3];
                    if (!onSeg(pw + 3 * v, a, b, &u, &d, foot))
                        continue;
                    float ab[3];
                    sub3(b, a, ab);
                    const float L = sqrtf(dot3(ab, ab));
                    if (u * L <= WELD_MERGE || (1.0f - u) * L <= WELD_MERGE) /* at an end: a corner join */
                        continue;
                    if (d > onTol * 0.5f && d < best)
                    {
                        best = d;
                        memcpy(bestFoot, foot, sizeof bestFoot);
                        found = 1;
                    }
                }
            }
            if (!found)
                continue;
            float old[3];
            memcpy(old, pw + 3 * v, sizeof old);
            for (size_t w = 0; w < n; ++w)
                if (same3(pw + 3 * w, old))
                    memcpy(pw + 3 * w, bestFoot, sizeof bestFoot);
            ++movedNow;
        }
        moved += movedNow;
        if (!movedNow)
            break;
    }
    return moved;
}

typedef struct
{
    float t;
    float p[3];
} Split;

static int cmpSplit(const void *a, const void *b)
{
    const float x = ((const Split *)a)->t, y = ((const Split *)b)->t;
    return x < y ? -1 : x > y ? 1 : 0;
}

static int pushCorner(Ps2xWeld10808Out *o, size_t *cap, const float *p, int tri, const float *w)
{
    if (o->n + 1 > *cap)
    {
        const size_t nc = *cap ? *cap * 2u : 96u;
        float *np = (float *)realloc(o->pos, nc * 3u * sizeof(float));
        if (!np)
            return 0;
        o->pos = np;
        int *nt = (int *)realloc(o->tri, nc * sizeof(int));
        if (!nt)
            return 0;
        o->tri = nt;
        float *nb = (float *)realloc(o->bary, nc * 3u * sizeof(float));
        if (!nb)
            return 0;
        o->bary = nb;
        *cap = nc;
    }
    memcpy(o->pos + 3 * o->n, p, 3 * sizeof(float));
    o->tri[o->n] = tri;
    memcpy(o->bary + 3 * o->n, w, 3 * sizeof(float));
    ++o->n;
    return 1;
}

/* 0. corners that are nearly the same point (under 2 mm apart) made exactly the same: onto a
      level corner there, else onto the first such corner of the group, so both sides of a join round alike */
static int near3(const float *a, const float *b)
{
    return fabsf(a[0] - b[0]) < WELD_MERGE && fabsf(a[1] - b[1]) < WELD_MERGE && fabsf(a[2] - b[2]) < WELD_MERGE;
}

static void mergeNear(float *pw, size_t n, const float *lw, size_t ln)
{
    for (size_t v = 0; v < n; ++v)
    {
        const float *to = NULL;
        for (size_t l = 0; l < ln && !to; ++l)
            if (near3(pw + 3 * v, lw + 3 * l))
                to = lw + 3 * l;
        for (size_t w = 0; w < v && !to; ++w)
            if (near3(pw + 3 * v, pw + 3 * w))
                to = pw + 3 * w;
        if (to)
            memcpy(pw + 3 * v, to, 3 * sizeof(float));
    }
}

/* 3. (port 10809) an outline corner of the group that sits on a level edge it can't share (not a level corner: the
      level's edge runs past it, so the level can't be split there) at the foot of an upright level face (a wall, the
      door threshold's front) goes tuck behind that face, away from the group: the boards' edge then runs just under
      it and the face hides the join. The burning house: the boards' edge along the door threshold has a corner in the
      middle of the threshold's front, which kept one hairline after 10808 (12-19). */
static int tuckUnderWalls(float *pw, size_t n, const float *lw, size_t ln, const float *ww, size_t wn, float tuck)
{
    if (!ww || wn < 3 || tuck <= 0.0f)
        return 0;
    float mid[3] = {0, 0, 0};
    for (size_t v = 0; v < n; ++v)
        for (int k = 0; k < 3; ++k)
            mid[k] += pw[3 * v + k] / (float)n;
    /* outline corners: on an edge used by only one triangle of the group */
    unsigned char *outl = (unsigned char *)calloc(n, 1);
    float *orig = (float *)malloc(n * 3u * sizeof(float));
    if (!outl || !orig)
    {
        free(outl);
        free(orig);
        return 0;
    }
    memcpy(orig, pw, n * 3u * sizeof(float));
    for (size_t t = 0; t + 2 < n; t += 3)
        for (int e = 0; e < 3; ++e)
        {
            const size_t ia = t + (size_t)e, ib = t + (size_t)((e + 1) % 3);
            int uses = 0;
            for (size_t u = 0; u + 2 < n; u += 3)
                for (int f = 0; f < 3; ++f)
                {
                    const float *p = pw + 3 * (u + (size_t)f), *q = pw + 3 * (u + (size_t)((f + 1) % 3));
                    if ((same3(p, pw + 3 * ia) && same3(q, pw + 3 * ib)) || (same3(p, pw + 3 * ib) && same3(q, pw + 3 * ia)))
                        ++uses;
                }
            if (uses == 1)
                outl[ia] = outl[ib] = 1;
        }
    int tucked = 0;
    for (size_t v = 0; v < n; ++v)
    {
        if (!outl[v])
            continue;
        const float *p = orig + 3 * v;
        int levelCorner = 0;
        for (size_t l = 0; l < ln && !levelCorner; ++l)
            levelCorner = near3(p, lw + 3 * l);
        for (size_t l = 0; l < wn && !levelCorner; ++l)
            levelCorner = near3(p, ww + 3 * l);
        if (levelCorner)
            continue;
        for (size_t w = 0; w + 2 < wn; w += 3)
        {
            const float *a = ww + 3 * w, *b = ww + 3 * (w + 1), *c = ww + 3 * (w + 2);
            /* the corner on one of this upright face's edges, inside it */
            int on = 0;
            for (int e = 0; e < 3 && !on; ++e)
            {
                const float *x = ww + 3 * (w + (size_t)e), *y = ww + 3 * (w + (size_t)((e + 1) % 3));
                float u, d, foot[3];
                on = onSeg(p, x, y, &u, &d, foot) && d < WELD_MERGE && u > 0.0f && u < 1.0f;
            }
            if (!on)
                continue;
            float ab[3], ac[3], nrm[3];
            sub3(b, a, ab);
            sub3(c, a, ac);
            nrm[0] = ab[1] * ac[2] - ab[2] * ac[1];
            nrm[1] = ab[2] * ac[0] - ab[0] * ac[2];
            nrm[2] = ab[0] * ac[1] - ab[1] * ac[0];
            const float len = sqrtf(dot3(nrm, nrm));
            if (len < 1e-9f)
                continue;
            for (int k = 0; k < 3; ++k)
                nrm[k] /= len;
            if (fabsf(nrm[1]) > 0.3f) /* not upright */
                continue;
            float toMid[3];
            sub3(mid, p, toMid);
            const float sgn = dot3(nrm, toMid) > 0.0f ? -1.0f : 1.0f; /* away from the group */
            float to[3];
            for (int k = 0; k < 3; ++k)
                to[k] = p[k] + sgn * tuck * (k == 1 ? 0.0f : nrm[k]);
            for (size_t q = 0; q < n; ++q)
                if (same3(orig + 3 * q, p))
                    memcpy(pw + 3 * q, to, sizeof to);
            ++tucked;
            break;
        }
    }
    free(outl);
    free(orig);
    return tucked;
}

int ps2xWeld10808(float *pw, size_t n, const int *owner, const float *lw, size_t ln, float moveTol, float onTol, int want,
                  Ps2xWeld10808Out *out)
{
    return ps2xWeld10809(pw, n, owner, lw, ln, NULL, 0, 0.0f, moveTol, onTol, want, out);
}

/* 4. split triangles at points lying on their edges (not at their ends): pts[0..npts) are point lists (corners). Only
      triangles whose owner is `want` (or all, want < 0). Each output corner keeps the ORIGINAL triangle it lies in and
      its weights over that triangle's corners: srcTri/srcBary give them for the input corners (NULL: input triangle t
      is original triangle t). Returns the number of edge splits, -1 on error. */
static int splitTris(const float *pw, size_t n, const int *owner, const int *srcTri, const float *srcBary,
                     const float *const *pts, const size_t *cnts, int npts, float onTol, int want, Ps2xWeld10808Out *out)
{
    size_t cap = 0;
    int splits = 0;
    enum { kMaxSplit = 64 };
    Split poly[3 * kMaxSplit + 3];
    memset(out, 0, sizeof *out);
    for (size_t t = 0; t + 2 < n; t += 3)
    {
        if (want >= 0 && owner[t / 3u] != want)
            continue;
        const float *c[3] = {pw + 3 * t, pw + 3 * (t + 1), pw + 3 * (t + 2)};
        const int ti = srcTri ? srcTri[t] : (int)(t / 3u);
        float cb[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}; /* each corner's weights over the original triangle */
        if (srcBary)
            for (int k = 0; k < 3; ++k)
                memcpy(cb[k], srcBary + 3 * (t + (size_t)k), sizeof cb[k]);
        size_t np = 0;
        int any = 0;
        for (int e = 0; e < 3; ++e)
        {
            const float *a = c[e], *b = c[(e + 1) % 3];
            poly[np].t = 0.0f;
            memcpy(poly[np].p, a, sizeof poly[np].p);
            ++np;
            Split on[kMaxSplit];
            size_t non = 0;
            float ab[3];
            sub3(b, a, ab);
            const float L = sqrtf(dot3(ab, ab));
            for (int src = 0; src < npts; ++src)
            {
                if (!pts[src])
                    continue;
                for (size_t v = 0; v < cnts[src]; ++v)
                {
                    const float *p = pts[src] + 3 * v;
                    float u, d, foot[3];
                    if (!onSeg(p, a, b, &u, &d, foot) || d > onTol)
                        continue;
                    if (u * L <= WELD_MERGE || (1.0f - u) * L <= WELD_MERGE)
                        continue;
                    int dup = 0;
                    for (size_t k = 0; k < non && !dup; ++k)
                        dup = fabsf(on[k].t - u) * L <= WELD_SAME;
                    if (dup || non >= kMaxSplit)
                        continue;
                    on[non].t = u;
                    memcpy(on[non].p, p, sizeof on[non].p); /* the neighbour's own point, so both sides match */
                    ++non;
                }
            }
            if (non)
            {
                qsort(on, non, sizeof on[0], cmpSplit);
                memcpy(poly + np, on, non * sizeof on[0]);
                np += non;
                splits += (int)non;
                any = 1;
            }
        }
        if (!any)
        {
            for (int k = 0; k < 3; ++k)
                if (!pushCorner(out, &cap, c[k], ti, cb[k]))
                    goto fail;
            continue;
        }
        /* fan from the middle: every piece has area, edges match their neighbours' corner to corner */
        float mid[3];
        for (int k = 0; k < 3; ++k)
            mid[k] = (c[0][k] + c[1][k] + c[2][k]) / 3.0f;
        float wm[3];
        for (int k = 0; k < 3; ++k)
            wm[k] = (cb[0][k] + cb[1][k] + cb[2][k]) / 3.0f;
        for (size_t k = 0; k < np; ++k)
        {
            const float *p = poly[k].p, *q = poly[(k + 1) % np].p;
            float lp[3], lq[3], wp[3], wq[3];
            bary3(p, c[0], c[1], c[2], lp);
            bary3(q, c[0], c[1], c[2], lq);
            for (int j = 0; j < 3; ++j)
            {
                wp[j] = lp[0] * cb[0][j] + lp[1] * cb[1][j] + lp[2] * cb[2][j];
                wq[j] = lq[0] * cb[0][j] + lq[1] * cb[1][j] + lq[2] * cb[2][j];
            }
            if (!pushCorner(out, &cap, mid, ti, wm) || !pushCorner(out, &cap, p, ti, wp) || !pushCorner(out, &cap, q, ti, wq))
                goto fail;
        }
    }
    return splits;
fail:
    ps2xWeld10808Free(out);
    return -1;
}

int ps2xWeld10809(float *pw, size_t n, const int *owner, const float *lw, size_t ln, const float *ww, size_t wn, float tuck,
                  float moveTol, float onTol, int want, Ps2xWeld10808Out *out)
{
    if (!pw || !owner || !out || n < 3 || n % 3u)
        return -1;
    memset(out, 0, sizeof *out);
    if (!lw)
        ln = 0;
    if (!ww)
        wn = 0;
    mergeNear(pw, n, lw, ln);
    moveOntoEdges(pw, n, moveTol, onTol);
    mergeNear(pw, n, lw, ln);
    if (!ww || wn < 3 || tuck <= 0.0f)
    {
        const float *pts[2] = {pw, lw};
        const size_t cnts[2] = {n, ln};
        return splitTris(pw, n, owner, NULL, NULL, pts, cnts, 2, onTol, want, out);
    }
    /* 10809: first every triangle of the group split at the level's corners on its edges (so a level corner at the end
       of a wall stays a corner of the boards when the corner next to it is tucked), then the tuck, then this part's
       triangles split at the group's and the level's corners */
    Ps2xWeld10808Out pre;
    {
        const float *pts[2] = {lw, ww};
        const size_t cnts[2] = {ln, wn};
        if (splitTris(pw, n, owner, NULL, NULL, pts, cnts, 2, onTol, -1, &pre) < 0)
            return -1;
    }
    int *preOwner = (int *)malloc((pre.n ? pre.n : 1) * sizeof(int));
    int *preTri = (int *)malloc((pre.n ? pre.n : 1) * sizeof(int));
    if (!preOwner || !preTri)
    {
        free(preOwner);
        free(preTri);
        ps2xWeld10808Free(&pre);
        return -1;
    }
    for (size_t k = 0; k < pre.n; ++k)
    {
        preTri[k] = pre.tri[k];
        preOwner[k / 3u] = owner[pre.tri[k]];
    }
    tuckUnderWalls(pre.pos, pre.n, lw, ln, ww, wn, tuck);
    const float *pts[3] = {pre.pos, lw, ww};
    const size_t cnts[3] = {pre.n, ln, wn};
    const int r = splitTris(pre.pos, pre.n, preOwner, preTri, pre.bary, pts, cnts, 3, onTol, want, out);
    free(preOwner);
    free(preTri);
    ps2xWeld10808Free(&pre);
    return r;
}

void ps2xWeld10808Free(Ps2xWeld10808Out *out)
{
    if (!out)
        return;
    free(out->pos);
    free(out->tri);
    free(out->bary);
    memset(out, 0, sizeof *out);
}
