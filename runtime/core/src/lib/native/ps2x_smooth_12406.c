/* port 12406: see the header. Plain C. */
#include "ps2x_smooth_12406.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tri12406
{
    float n[3];
    float area;
} Tri12406;

/* one corner of a triangle, at a point: sorted by point, then by the order the old list was filled in */
typedef struct Corner12406
{
    uint64_t key;
    uint32_t seq; /* the order (mesh, triangle, corner) */
    uint32_t tri; /* the triangle, counted over all meshes */
} Corner12406;

int ps2xSmooth12406On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12406_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

static uint64_t keyOf(const float *p) /* (1 cm, +-10 km) */
{
    const uint64_t x = (uint64_t)(uint32_t)lroundf(p[0] * 100.0f) & 0x1FFFFFu;
    const uint64_t y = (uint64_t)(uint32_t)lroundf(p[1] * 100.0f) & 0x1FFFFFu;
    const uint64_t z = (uint64_t)(uint32_t)lroundf(p[2] * 100.0f) & 0x1FFFFFu;
    return x | (y << 21) | (z << 42);
}

static int byPoint(const void *a, const void *b)
{
    const Corner12406 *x = (const Corner12406 *)a, *y = (const Corner12406 *)b;
    if (x->key != y->key)
        return x->key < y->key ? -1 : 1;
    return x->seq < y->seq ? -1 : (x->seq > y->seq ? 1 : 0);
}

int ps2xSmooth12406(ShoSmoothMesh12406 *meshes, size_t count, float keepCos, float sameFace, size_t *changedOut,
                    size_t *totalOut)
{
    size_t mi, t, v, k, nTris = 0, nCorners = 0, maxFloats = 0, changed = 0, total = 0;
    size_t *base;
    Tri12406 *tris;
    Corner12406 *corners;
    uint32_t *first, *last; /* per seq: the corners at the same point [first, last) in sorted order */
    float *stored;
    double vote = 0.0;
    float wind;
    uint32_t seq;

    base = (size_t *)malloc((count + 1u) * sizeof *base);
    if (!base)
        return 0;
    for (mi = 0; mi < count; ++mi)
    {
        base[mi] = nTris;
        nTris += meshes[mi].floats / 9u;
        if (meshes[mi].floats > maxFloats)
            maxFloats = meshes[mi].floats;
    }
    base[count] = nTris;
    tris = (Tri12406 *)malloc((nTris ? nTris : 1u) * sizeof *tris);
    if (!tris)
    {
        free(base);
        return 0;
    }
    /* the triangles' winding: levels are drawn with back faces culled (0174), so it's one way all over; which way
     * round is taken from the stored normals, area-weighted over the whole level */
    for (mi = 0; mi < count; ++mi)
    {
        const ShoSmoothMesh12406 *m = &meshes[mi];
        const size_t nt = m->floats / 9u;
        for (t = 0; t < nt; ++t)
        {
            const float *p = &m->pos[t * 9u];
            const float a[3] = {p[3] - p[0], p[4] - p[1], p[5] - p[2]}, b[3] = {p[6] - p[0], p[7] - p[1], p[8] - p[2]};
            const float c[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
            const float len = sqrtf(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
            Tri12406 *tr = &tris[base[mi] + t];
            tr->area = 0.5f * len;
            for (k = 0; k < 3; ++k)
                tr->n[k] = len > 1e-12f ? c[k] / len : 0.0f;
            if (len > 1e-12f && m->nrm)
            {
                const float *q = &m->nrm[t * 9u];
                vote += (double)tr->area * ((q[0] + q[3] + q[6]) * tr->n[0] + (q[1] + q[4] + q[7]) * tr->n[1] + (q[2] + q[5] + q[8]) * tr->n[2]);
            }
            if (tr->area > 1e-8f)
                nCorners += 3u;
        }
    }
    wind = vote < 0.0 ? -1.0f : 1.0f;

    corners = (Corner12406 *)malloc((nCorners ? nCorners : 1u) * sizeof *corners);
    first = (uint32_t *)malloc((nCorners ? nCorners : 1u) * sizeof *first);
    last = (uint32_t *)malloc((nCorners ? nCorners : 1u) * sizeof *last);
    stored = (float *)malloc((maxFloats ? maxFloats : 1u) * sizeof *stored);
    if (!corners || !first || !last || !stored)
    {
        free(corners);
        free(first);
        free(last);
        free(stored);
        free(tris);
        free(base);
        return 0;
    }
    seq = 0;
    for (mi = 0; mi < count; ++mi)
        for (t = 0; t < meshes[mi].floats / 9u; ++t)
            if (tris[base[mi] + t].area > 1e-8f)
                for (v = 0; v < 3; ++v)
                {
                    corners[seq].key = keyOf(&meshes[mi].pos[t * 9u + v * 3u]);
                    corners[seq].seq = seq;
                    corners[seq].tri = (uint32_t)(base[mi] + t);
                    ++seq;
                }
    qsort(corners, nCorners, sizeof *corners, byPoint);
    for (k = 0; k < nCorners;)
    {
        size_t e = k + 1u, j;
        while (e < nCorners && corners[e].key == corners[k].key)
            ++e;
        for (j = k; j < e; ++j)
        {
            first[corners[j].seq] = (uint32_t)k;
            last[corners[j].seq] = (uint32_t)e;
        }
        k = e;
    }

    seq = 0;
    for (mi = 0; mi < count; ++mi)
    {
        ShoSmoothMesh12406 *m = &meshes[mi];
        const size_t nt = m->floats / 9u;
        if (!m->nrm)
        {
            for (t = 0; t < nt; ++t)
                if (tris[base[mi] + t].area > 1e-8f)
                    seq += 3u;
            continue;
        }
        memcpy(stored, m->nrm, m->floats * sizeof *stored); /* (each corner judged on the game's own normals) */
        for (t = 0; t < nt; ++t)
        {
            const Tri12406 *own = &tris[base[mi] + t];
            if (own->area <= 1e-8f)
                continue;
            for (v = 0; v < 3; ++v, ++seq)
            {
                const size_t vi = t * 9u + v * 3u;
                float s[3] = {0.0f, 0.0f, 0.0f}, sl, ql;
                const float *q;
                uint32_t j;
                ++total;
                for (j = first[seq]; j < last[seq]; ++j)
                {
                    const Tri12406 *o = &tris[corners[j].tri];
                    if (o->n[0] * own->n[0] + o->n[1] * own->n[1] + o->n[2] * own->n[2] < sameFace)
                        continue;
                    for (k = 0; k < 3; ++k)
                        s[k] += o->area * o->n[k];
                }
                sl = sqrtf(s[0] * s[0] + s[1] * s[1] + s[2] * s[2]);
                if (sl <= 1e-12f)
                    continue;
                for (k = 0; k < 3; ++k)
                    s[k] *= wind / sl;
                q = &stored[vi];
                ql = sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
                if (ql > 1e-6f && (q[0] * s[0] + q[1] * s[1] + q[2] * s[2]) / ql >= keepCos)
                    continue; /* the stored normal fits the surface: kept */
                for (k = 0; k < 3; ++k)
                    m->nrm[vi + k] = s[k];
                ++changed;
            }
        }
    }
    free(corners);
    free(first);
    free(last);
    free(stored);
    free(tris);
    free(base);
    *changedOut = changed;
    *totalOut = total;
    return 1;
}
