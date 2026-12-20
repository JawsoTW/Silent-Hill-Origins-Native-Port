/* port 10801: THE BURNING HOUSE FLOOR'S GAPS AND OFF COLOUR (12-18: gaps between the floorboards where Travis
 * falls through, both PS2 and PSP, plus the piece's colour not matching).
 *
 * What the discs hold (asset-index/checks/FLOOR_GAPS_DH.md): the floor that gives way (dh_2_shrine, a 57-triangle
 * clump of planks in rwID_RWS {10690F6C-...}) sits in a hole cut in the level's floor. Most of its outline meets the
 * hole's edge exactly, but some corners are 1-5 mm off and a few 2-10 cm, and one group of planks is 11.7 mm below
 * the floor: on the PS2's 640x448 picture those cracks were under a pixel, at PC sizes they show the dark under the
 * floor. Port 4406 gives such a piece the level's colours as an average of the level corners within 1.5 m, close but
 * not equal where the two meet.
 *
 * This file does the fitting, once per piece where it rests (4406's bake): each corner on the piece's outline that is
 * within maxSnap of a level edge (same height within 2.5 cm) is moved onto the nearest point of that edge and takes
 * the level's colour there (the edge's two baked colours blended), so piece and floor meet with no crack and the
 * same colour; first, every corner up to maxLift below the floor around it is lifted to the floor's height. Corners
 * inside the piece are left where they are (their colours stay 4406's). An outline corner with no level edge near it
 * (the break pattern between the piece's own planks, 1-12 mm apart) joins the next plank: near corners of different
 * planks all go to one of them, else the corner goes onto the next plank's nearest edge (at its lifted height), up to
 * maxSnapPiece. Checked on the PS2 disc's dh_2_shrine data (1 mm grid over the piece): uncovered floor 991 -> 34 mm2,
 * every corner at the floor's height after. Plain C; two small buffers per bake (once per piece).
 */
#include "ps2x_seam_10801.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SEAM_KEY_EPS 0.0005f /* 0.5 mm: two corners are the same point */

static int samePoint(const float *a, const float *b)
{
    return fabsf(a[0] - b[0]) < SEAM_KEY_EPS && fabsf(a[1] - b[1]) < SEAM_KEY_EPS && fabsf(a[2] - b[2]) < SEAM_KEY_EPS;
}

/* whether the piece's edge a-b (corners ia, ib) is used by only one of its triangles: the piece's outline */
static int outlineEdge(const float *pw, size_t n, size_t ia, size_t ib)
{
    size_t uses = 0;
    for (size_t t = 0; t + 2 < n; t += 3)
        for (int e = 0; e < 3; ++e)
        {
            const float *p = pw + 3 * (t + (size_t)e), *q = pw + 3 * (t + (size_t)((e + 1) % 3));
            if ((samePoint(p, pw + 3 * ia) && samePoint(q, pw + 3 * ib)) || (samePoint(p, pw + 3 * ib) && samePoint(q, pw + 3 * ia)))
                ++uses;
        }
    return uses == 1;
}

int ps2xSeam10801Fit(float *pw, uint8_t *prgba, size_t n, const float *lw, const uint8_t *lrgba, size_t ln, float maxSnap,
                     float maxLift, float maxSnapPiece)
{
    if (!pw || n < 3 || !lw || ln < 3)
        return 0;
    /* 1. which corners are on the outline (worked out on the corners as they came, before any moves) */
    unsigned char onOutline[4096];
    if (n > sizeof onOutline)
        return 0;
    memset(onOutline, 0, n);
    for (size_t t = 0; t + 2 < n; t += 3)
        for (int e = 0; e < 3; ++e)
        {
            const size_t ia = t + (size_t)e, ib = t + (size_t)((e + 1) % 3);
            if (outlineEdge(pw, n, ia, ib))
                onOutline[ia] = onOutline[ib] = 1;
        }
    /* every copy of an outline corner (the mesh is not indexed) is an outline corner too */
    for (size_t i = 0; i < n; ++i)
        if (!onOutline[i])
            for (size_t j = 0; j < n; ++j)
                if (onOutline[j] && samePoint(pw + 3 * i, pw + 3 * j))
                {
                    onOutline[i] = 2;
                    break;
                }
    int moved = 0;
    float (*moves)[3] = (float (*)[3])malloc(n * sizeof *moves);
    float *liftY = (float *)malloc(n * sizeof *liftY);
    unsigned char hit[4096];
    if (!moves || !liftY)
    {
        free(moves);
        free(liftY);
        return 0;
    }
    memset(hit, 0, n);
    /* 2. every corner's height first: a corner up to maxLift below the floor around it (the up-facing level
          triangles' corners within 1.5 m) is lifted onto it, so step 4 below joins planks at the lifted height */
    for (size_t i = 0; i < n; ++i)
    {
        const float *p = pw + 3 * i;
        double hs = 0.0;
        int hn = 0;
        for (size_t t = 0; t + 2 < ln; t += 3)
        {
            const float *a = lw + 3 * t, *b = a + 3, *c = a + 6;
            const float ux = b[0] - a[0], uy = b[1] - a[1], uz = b[2] - a[2], vx = c[0] - a[0], vy = c[1] - a[1], vz = c[2] - a[2];
            const float nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
            const float nl = sqrtf(nx * nx + ny * ny + nz * nz);
            if (nl < 1e-9f || fabsf(ny) / nl < 0.95f)
                continue;
            for (int k = 0; k < 3; ++k)
            {
                const float *q = a + 3 * k;
                const float dx = q[0] - p[0], dz = q[2] - p[2];
                if (dx * dx + dz * dz <= 1.5f * 1.5f && fabsf(q[1] - p[1]) < 0.1f)
                {
                    hs += q[1];
                    ++hn;
                }
            }
        }
        liftY[i] = p[1];
        if (hn > 0)
        {
            const float h = (float)(hs / hn);
            if (p[1] < h && h - p[1] <= maxLift)
                liftY[i] = h;
        }
    }
    for (size_t i = 0; i < n; ++i)
    {
        const float *p = pw + 3 * i;
        float np[3] = {p[0], liftY[i], p[2]};
        /* 3. an outline corner onto the nearest level edge */
        if (onOutline[i])
        {
            float best = maxSnap, bq[3] = {0, 0, 0}, bt = 0.0f;
            size_t ba = 0, bb = 0;
            int found = 0;
            for (size_t t = 0; t + 2 < ln; t += 3)
                for (int e = 0; e < 3; ++e)
                {
                    const size_t ia = t + (size_t)e, ib = t + (size_t)((e + 1) % 3);
                    const float *a = lw + 3 * ia, *b = lw + 3 * ib;
                    const float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
                    const float l2 = dx * dx + dy * dy + dz * dz;
                    float u = l2 > 1e-12f ? ((np[0] - a[0]) * dx + (np[1] - a[1]) * dy + (np[2] - a[2]) * dz) / l2 : 0.0f;
                    u = u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
                    const float q[3] = {a[0] + u * dx, a[1] + u * dy, a[2] + u * dz};
                    if (fabsf(q[1] - np[1]) > 0.025f)
                        continue;
                    const float ex = q[0] - np[0], ey = q[1] - np[1], ez = q[2] - np[2];
                    const float d = sqrtf(ex * ex + ey * ey + ez * ez);
                    if (d < best || (!found && d <= maxSnap))
                    {
                        best = d;
                        memcpy(bq, q, sizeof bq);
                        bt = u;
                        ba = ia;
                        bb = ib;
                        found = 1;
                    }
                }
            /* a level corner within 6 mm wins over a point along an edge (both sides then share the exact point) */
            for (size_t v = 0; v < ln; ++v)
            {
                const float *q = lw + 3 * v;
                const float ex = q[0] - np[0], ey = q[1] - np[1], ez = q[2] - np[2];
                if (ex * ex + ey * ey + ez * ez <= 0.006f * 0.006f)
                {
                    memcpy(bq, q, sizeof bq);
                    ba = bb = v;
                    bt = 0.0f;
                    found = 1;
                    break;
                }
            }
            if (found)
            {
                memcpy(np, bq, sizeof np);
                if (prgba && lrgba)
                    for (int k = 0; k < 4; ++k)
                        prgba[4 * i + (size_t)k] = (uint8_t)(lrgba[4 * ba + (size_t)k] + (lrgba[4 * bb + (size_t)k] - lrgba[4 * ba + (size_t)k]) * bt + 0.5f);
                hit[i] = 1;
            }
        }
        /* 4. an outline corner still off: onto the nearest edge of another of the piece's own planks (they are
              separate meshes that meet along the break pattern, up to a few mm apart: the cracks between boards) */
        if (onOutline[i] && !hit[i] && maxSnapPiece > 0.0f)
        {
            float best = maxSnapPiece, bq[3] = {0, 0, 0};
            int found = 0;
            for (size_t t = 0; t + 2 < n; t += 3)
            {
                if (samePoint(pw + 3 * t, p) || samePoint(pw + 3 * (t + 1), p) || samePoint(pw + 3 * (t + 2), p))
                    continue; /* a triangle this corner belongs to */
                for (int e = 0; e < 3; ++e)
                {
                    const size_t ia = t + (size_t)e, ib = t + (size_t)((e + 1) % 3);
                    /* the other plank's edge at its lifted height */
                    const float a[3] = {pw[3 * ia], liftY[ia], pw[3 * ia + 2]}, b[3] = {pw[3 * ib], liftY[ib], pw[3 * ib + 2]};
                    const float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
                    const float l2 = dx * dx + dy * dy + dz * dz;
                    float u = l2 > 1e-12f ? ((np[0] - a[0]) * dx + (np[1] - a[1]) * dy + (np[2] - a[2]) * dz) / l2 : 0.0f;
                    u = u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
                    const float q[3] = {a[0] + u * dx, a[1] + u * dy, a[2] + u * dz};
                    const float ex = q[0] - np[0], ey = q[1] - np[1], ez = q[2] - np[2];
                    const float d = sqrtf(ex * ex + ey * ey + ez * ez);
                    if (d < best)
                    {
                        best = d;
                        memcpy(bq, q, sizeof bq);
                        found = 1;
                    }
                }
            }
            /* corners of different planks within reach of each other all go to the same one of them (the lowest
               x, then z, then y), so two near corners never swap places */
            const float *rep = p;
            size_t repI = i;
            for (size_t v = 0; v < n; ++v)
            {
                const float *q = pw + 3 * v;
                const float ex = q[0] - p[0], ey = q[1] - p[1], ez = q[2] - p[2];
                if (ex * ex + ey * ey + ez * ez > maxSnapPiece * maxSnapPiece)
                    continue;
                if (q[0] < rep[0] || (q[0] == rep[0] && (q[2] < rep[2] || (q[2] == rep[2] && q[1] < rep[1]))))
                {
                    rep = q;
                    repI = v;
                }
            }
            if (rep != p && !samePoint(rep, p))
            {
                bq[0] = rep[0];
                bq[1] = liftY[repI]; /* at its lifted height */
                bq[2] = rep[2];
                found = 2;
            }
            if (found)
                memcpy(np, bq, sizeof np);
        }
        memcpy(moves[i], np, sizeof np);
    }
    for (size_t i = 0; i < n; ++i)
    {
        float *p = pw + 3 * i;
        if (hit[i] || p[0] != moves[i][0] || p[1] != moves[i][1] || p[2] != moves[i][2])
            ++moved;
        memcpy(p, moves[i], sizeof moves[i]);
    }
    free(moves);
    free(liftY);
    return moved;
}

void ps2xSeam10801ToLocal(const float *m, const float *w, float *out)
{
    /* w = p.x * right + p.y * up + p.z * at + pos: solve the 3x3 */
    const float a = m[0], b = m[4], c = m[8], d = m[1], e = m[5], f = m[9], g = m[2], h = m[6], k = m[10];
    const float x = w[0] - m[12], y = w[1] - m[13], z = w[2] - m[14];
    const float det = a * (e * k - f * h) - b * (d * k - f * g) + c * (d * h - e * g);
    if (fabsf(det) < 1e-12f)
    {
        out[0] = x;
        out[1] = y;
        out[2] = z;
        return;
    }
    const float inv = 1.0f / det;
    out[0] = (x * (e * k - f * h) - b * (y * k - f * z) + c * (y * h - e * z)) * inv;
    out[1] = (a * (y * k - f * z) - x * (d * k - f * g) + c * (d * z - y * g)) * inv;
    out[2] = (a * (e * z - y * h) - b * (d * z - y * g) + x * (d * h - e * g)) * inv;
}
