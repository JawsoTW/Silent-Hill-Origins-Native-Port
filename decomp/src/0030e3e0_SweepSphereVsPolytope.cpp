// 0x30E3E0 SweepSphereVsPolytope (poly, from, to, hit) with f12 = radius: moves a sphere from `from` toward `to` against a convex polytope.
// poly: +4 vertices (3 floats), +8 per vertex the start of its edge run in +0x18 (u16 edge numbers), +0xC face normals,
// +0x10 per face the start of its edge run, +0x14 edges of 12 bytes (+0 1 / length, +4 / +6 the end vertices,
// +8 / +0xA the two faces), +0x1C / +0x1E / +0x20 the vertex, face and half-edge counts.
// First it finds the feature nearest the start (the face it is most in front of, then that face's edge it is most
// outside of, then an end vertex of that edge): state 0 vertex, 1 edge, 2 face, 3 already inside. Then it walks, at most
// vertices + faces + edges steps: each step sweeps the sphere against the feature (0x2AA9B8 vertex, 0x2AA350 edge
// cylinder, 0x2AA8E8 face plane) and against the planes where the nearest feature changes (the edges around a vertex,
// the faces beside an edge, the edges of a face); the nearest crossing (num, den at sp+0x80) wins. Hitting the feature
// ends the walk: hit +4 the centre, +0x10 the normal, +0x1C the summed fraction, and 1 is returned. A change of feature
// moves the sphere there and steps again; 0 is returned when nothing is hit. Floats are kept at register level (the
// exact order, f0 at the end and the f12 each callee sees)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x30E3E0, SweepSphereVsPolytope, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    float *const f = ctx->f;
    const float saved20 = f[20], saved21 = f[21], saved22 = f[22];
    const Frame frame(ctx, 0x1F0);
    // the frame: +0 delta (to - pos), +0x10 the normal, +0x20 to, +0x30 pos, +0x80 the nearest crossing (num, den),
    // +0x90 / +0xB0 / +0xC0 / +0xF0 candidates, +0xA0 / +0xD0 / +0x100 / +0x110 edge vectors, +0x120 the start face * 12
    const uint32_t sp = frame.at(0), delta = sp, normal = sp + 0x10, end = sp + 0x20, pos = sp + 0x30, best = sp + 0x80;
    auto copy8 = [&](uint32_t dst, uint32_t src) { g.st64(dst, g.ld64(src)); };
    auto copy12 = [&](uint32_t dst, uint32_t src) { copy8(dst, src); g.st32(dst + 8, g.ld32(src + 8)); };
    auto vertex = [&](uint32_t i) { return g.ld32(poly + 4) + 12 * i; };
    auto faceNormal = [&](uint32_t i) { return g.ld32(poly + 0xC) + 12 * i; };
    auto edge = [&](uint32_t i) { return g.ld32(poly + 0x14) + 12 * i; };
    auto lo = [&](uint32_t e) { return vertex(g.ld16(e + 4)); }; // an edge's first end
    auto hi = [&](uint32_t e) { return vertex(g.ld16(e + 6)); }; // its second end
    f[20] = f[12]; // the radius
    copy12(pos, from);
    copy12(end, to);
    f[1] = g.ldf(end + 0);
    f[3] = g.ldf(pos + 0);
    f[2] = g.ldf(end + 4);
    f[5] = g.ldf(pos + 4);
    f[1] = sub_s(f[1], f[3]);
    f[0] = g.ldf(end + 8);
    f[4] = g.ldf(pos + 8);
    f[2] = sub_s(f[2], f[5]);
    g.stf(delta + 0, f[1]);
    f[0] = sub_s(f[0], f[4]);
    g.stf(delta + 4, f[2]);
    g.stf(delta + 8, f[0]);
    const uint32_t faces = g.ld16(poly + 0x1E);
    uint32_t steps = (g.ld16(poly + 0x1C) + faces + (g.ld16(poly + 0x20) >> 1)) & 0xFFFF;
    uint32_t state, feature = 0, startFace = 0;
    int32_t r = 0;  // the result of the feature's own sweep
    // the face the start is most in front of
    f[8] = g.ldf(0x6B3DE0u); // -FLT_MAX
    if (faces != 0)
    {
        f[10] = f[3];
        f[9] = f[5];
        f[7] = f[4];
        for (uint32_t i = 0; i < faces; ++i)
        {
            const uint32_t n = faceNormal(i);
            const uint32_t v = lo(edge(g.ld16(g.ld32(poly + 0x10) + 2 * i)));
            f[4] = g.ldf(n + 0);
            f[6] = g.ldf(n + 4);
            f[5] = g.ldf(n + 8);
            f[3] = mul_s(f[10], f[4]);
            f[0] = mul_s(f[9], f[6]);
            f[1] = mul_s(f[7], f[5]);
            f[3] = add_s(f[3], f[0]);
            f[3] = add_s(f[3], f[1]);
            f[0] = g.ldf(v + 0);
            f[2] = g.ldf(v + 4);
            f[0] = mul_s(f[0], f[4]);
            f[1] = g.ldf(v + 8);
            f[2] = mul_s(f[2], f[6]);
            f[1] = mul_s(f[1], f[5]);
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            f[3] = sub_s(f[3], f[0]);
            if (lt_s(f[8], f[3]))
            {
                f[8] = f[3];
                startFace = i;
            }
        }
    }
    f[0] = 0.0f;
    if (le_s(f[8], f[0]))
    {
        state = 3; // behind every face: inside already
        goto walk;
    }
    {
        // the edge of that face the start is most outside of
        const uint32_t run = g.ld32(poly + 0x10) + 2 * startFace;
        const uint32_t last = g.ld16(run + 2);
        int32_t bestEdge = -1;
        f[8] = g.ldf(0x6B3DE0u);
        uint32_t e = g.ld16(run);
        if (e < last)
        {
            const uint32_t n = faceNormal(startFace);
            f[11] = g.ldf(pos + 0);
            f[10] = g.ldf(pos + 4);
            f[9] = g.ldf(pos + 8);
            do
            {
                const uint32_t ed = edge(e), p0 = lo(ed), p1 = hi(ed);
                f[4] = g.ldf(p1 + 0);
                f[0] = g.ldf(p0 + 0);
                f[4] = sub_s(f[4], f[0]);
                g.stf(sp + 0x40, f[4]);
                f[0] = g.ldf(p0 + 4);
                f[3] = g.ldf(p1 + 4);
                f[3] = sub_s(f[3], f[0]);
                g.stf(sp + 0x44, f[3]);
                f[2] = g.ldf(p1 + 8);
                f[0] = g.ldf(p0 + 8);
                f[2] = sub_s(f[2], f[0]);
                g.stf(sp + 0x48, f[2]);
                // edge x normal, times the edge's 1 / length
                f[5] = g.ldf(n + 8);
                f[0] = g.ldf(n + 4);
                f[5] = mul_s(f[3], f[5]);
                f[0] = mul_s(f[2], f[0]);
                f[5] = sub_s(f[5], f[0]);
                g.stf(sp + 0x50, f[5]);
                f[1] = g.ldf(n + 0);
                f[0] = g.ldf(n + 8);
                f[2] = mul_s(f[2], f[1]);
                f[0] = mul_s(f[4], f[0]);
                f[2] = sub_s(f[2], f[0]);
                g.stf(sp + 0x54, f[2]);
                f[0] = g.ldf(n + 4);
                f[1] = g.ldf(n + 0);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[1]);
                f[4] = sub_s(f[4], f[3]);
                g.stf(sp + 0x58, f[4]);
                f[0] = g.ldf(ed);
                f[5] = mul_s(f[5], f[0]);
                g.stf(sp + 0x50, f[5]);
                f[0] = g.ldf(ed);
                f[2] = mul_s(f[2], f[0]);
                g.stf(sp + 0x54, f[2]);
                f[0] = g.ldf(ed);
                f[4] = mul_s(f[4], f[0]);
                g.stf(sp + 0x58, f[4]);
                f[6] = mul_s(f[11], f[5]);
                f[1] = mul_s(f[10], f[2]);
                f[7] = mul_s(f[9], f[4]);
                f[6] = add_s(f[6], f[1]);
                f[6] = add_s(f[6], f[7]);
                f[0] = g.ldf(p0 + 0);
                f[3] = g.ldf(p0 + 4);
                f[0] = mul_s(f[0], f[5]);
                f[1] = g.ldf(p0 + 8);
                f[3] = mul_s(f[3], f[2]);
                f[1] = mul_s(f[1], f[4]);
                f[0] = add_s(f[0], f[3]);
                f[0] = add_s(f[0], f[1]);
                f[6] = sub_s(f[6], f[0]);
                if (lt_s(f[8], f[6]))
                {
                    f[8] = f[6];
                    bestEdge = static_cast<int32_t>(e);
                }
                e = (e + 1) & 0xFFFF;
            } while (e < last);
        }
        f[7] = 0.0f;
        if (le_s(f[8], f[7]))
        {
            state = 2; // inside every edge plane: over the face
            feature = startFace;
            goto walk;
        }
        // over that edge: is the start beside it, or past one of its ends?
        const uint32_t ed = edge(static_cast<uint32_t>(bestEdge)), p0 = lo(ed), p1 = hi(ed);
        f[6] = g.ldf(p1 + 0);
        f[0] = g.ldf(p0 + 0);
        f[6] = sub_s(f[6], f[0]);
        g.stf(sp + 0x60, f[6]);
        f[0] = g.ldf(p0 + 4);
        f[5] = g.ldf(p1 + 4);
        f[5] = sub_s(f[5], f[0]);
        g.stf(sp + 0x64, f[5]);
        f[4] = g.ldf(p1 + 8);
        f[0] = g.ldf(p0 + 8);
        f[4] = sub_s(f[4], f[0]);
        g.stf(sp + 0x68, f[4]);
        f[3] = g.ldf(pos + 0);
        f[2] = g.ldf(pos + 4);
        f[1] = g.ldf(pos + 8);
        f[0] = g.ldf(p0 + 0);
        f[3] = sub_s(f[3], f[0]);
        g.stf(sp + 0x70, f[3]);
        f[0] = g.ldf(p0 + 4);
        f[2] = sub_s(f[2], f[0]);
        g.stf(sp + 0x74, f[2]);
        f[0] = g.ldf(p0 + 8);
        f[1] = sub_s(f[1], f[0]);
        g.stf(sp + 0x78, f[1]);
        f[6] = mul_s(f[6], f[3]);
        f[5] = mul_s(f[5], f[2]);
        f[4] = mul_s(f[4], f[1]);
        f[6] = add_s(f[6], f[5]);
        f[1] = add_s(f[6], f[4]);
        state = 0;
        if (lt_s(f[1], f[7]))
        {
            feature = g.ld16(ed + 4); // before the first end
            goto walk;
        }
        f[0] = g.ldf(ed);
        f[2] = 1.0f;
        f[1] = mul_s(f[1], f[0]);
        f[1] = mul_s(f[1], f[0]);
        if (lt_s(f[2], f[1]))
        {
            feature = g.ld16(ed + 6); // past the second end
            goto walk;
        }
        feature = static_cast<uint32_t>(bestEdge) & 0xFFFF;
        state = 1;
    }

    walk:
    g.st32(hit + 0x1C, 0);
    g.st32(sp + 0x120, startFace * 12);
    f[22] = 1.0f;
    f[21] = g.ldf(hit + 0x1C); // 0
    for (;;)
    {
        if (state == 3)
        {
            copy12(normal, g.ld32(sp + 0x120) + g.ld32(poly + 0xC)); // the start face's normal
            goto found;
        }
        if (state == 2)
        {
            // over a face: its plane, pushed out by the radius
            const uint32_t n = faceNormal(feature);
            const uint32_t v = lo(edge(g.ld16(g.ld32(poly + 0x10) + 2 * feature)));
            f[3] = g.ldf(n + 0);
            f[4] = g.ldf(n + 4);
            f[2] = g.ldf(n + 8);
            f[12] = g.ldf(v + 0);
            f[1] = g.ldf(v + 4);
            f[12] = mul_s(f[12], f[3]);
            f[0] = g.ldf(v + 8);
            f[1] = mul_s(f[1], f[4]);
            f[0] = mul_s(f[0], f[2]);
            f[12] = add_s(f[12], f[1]);
            f[12] = add_s(f[12], f[0]);
            f[12] = add_s(f[12], f[20]);
            r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA8E8u, {best, pos, delta, n}));
            // PS2RECOMP-QUIRK: bltz / blez test only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
            if (r < 0)
                goto miss;
            f[0] = g.ldf(best);
            if (r > 0 && eq_s(f[0], f[21])) // touching the face already
            {
                copy12(normal, faceNormal(feature));
                goto found;
            }
            // the face's edges: the planes out of the face
            int32_t next = -1;
            const uint32_t run = g.ld32(poly + 0x10) + 2 * feature;
            uint32_t e = g.ld16(run);
            if (e < g.ld16(run + 2))
            {
                f[9] = 0.0f;
                do
                {
                    const uint32_t ed = edge(e), p0 = lo(ed), p1 = hi(ed);
                    f[5] = g.ldf(p1 + 0);
                    f[0] = g.ldf(p0 + 0);
                    f[5] = sub_s(f[5], f[0]);
                    g.stf(sp + 0x100, f[5]);
                    f[0] = g.ldf(p0 + 4);
                    f[3] = g.ldf(p1 + 4);
                    f[3] = sub_s(f[3], f[0]);
                    g.stf(sp + 0x104, f[3]);
                    f[2] = g.ldf(p1 + 8);
                    f[0] = g.ldf(p0 + 8);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(sp + 0x108, f[2]);
                    const uint32_t fn = faceNormal(feature);
                    f[4] = g.ldf(fn + 8);
                    f[0] = g.ldf(fn + 4);
                    f[4] = mul_s(f[3], f[4]);
                    f[0] = mul_s(f[2], f[0]);
                    f[4] = sub_s(f[4], f[0]);
                    g.stf(sp + 0x110, f[4]);
                    f[1] = g.ldf(fn + 0);
                    f[0] = g.ldf(fn + 8);
                    f[2] = mul_s(f[2], f[1]);
                    f[0] = mul_s(f[5], f[0]);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(sp + 0x114, f[2]);
                    f[0] = g.ldf(fn + 0);
                    f[1] = g.ldf(fn + 4);
                    f[3] = mul_s(f[3], f[0]);
                    f[5] = mul_s(f[5], f[1]);
                    f[5] = sub_s(f[5], f[3]);
                    g.stf(sp + 0x118, f[5]);
                    f[0] = g.ldf(ed);
                    f[7] = mul_s(f[4], f[0]);
                    g.stf(sp + 0x110, f[7]);
                    f[0] = g.ldf(ed);
                    f[6] = mul_s(f[2], f[0]);
                    g.stf(sp + 0x114, f[6]);
                    f[0] = g.ldf(ed);
                    f[5] = mul_s(f[5], f[0]);
                    g.stf(sp + 0x118, f[5]);
                    f[0] = g.ldf(delta + 0);
                    f[2] = g.ldf(delta + 4);
                    f[0] = mul_s(f[0], f[7]);
                    f[1] = g.ldf(delta + 8);
                    f[2] = mul_s(f[2], f[6]);
                    f[1] = mul_s(f[1], f[5]);
                    f[0] = add_s(f[0], f[2]);
                    f[8] = add_s(f[0], f[1]);
                    g.stf(sp + 0xF4, f[8]);
                    if (lt_s(f[9], f[8])) // moving out through this edge's plane
                    {
                        f[2] = g.ldf(pos + 0);
                        f[1] = g.ldf(pos + 4);
                        f[2] = mul_s(f[7], f[2]);
                        f[4] = g.ldf(pos + 8);
                        f[1] = mul_s(f[6], f[1]);
                        f[4] = mul_s(f[5], f[4]);
                        f[0] = g.ldf(p0 + 0);
                        f[2] = add_s(f[2], f[1]);
                        f[3] = g.ldf(p0 + 4);
                        f[0] = mul_s(f[7], f[0]);
                        f[1] = g.ldf(p0 + 8);
                        f[3] = mul_s(f[6], f[3]);
                        f[1] = mul_s(f[5], f[1]);
                        f[2] = add_s(f[2], f[4]);
                        f[0] = add_s(f[0], f[3]);
                        f[0] = add_s(f[0], f[1]);
                        f[2] = sub_s(f[0], f[2]);
                        g.stf(sp + 0xF0, f[2]);
                        if (le_s(f[2], f[8])) // within this move
                        {
                            f[1] = g.ldf(best + 4);
                            f[0] = g.ldf(best);
                            f[1] = mul_s(f[2], f[1]);
                            f[0] = mul_s(f[0], f[8]);
                            if (lt_s(f[1], f[0])) // nearer than the best so far (which is not checked to exist)
                            {
                                copy8(best, sp + 0xF0);
                                r = 1;
                                next = static_cast<int32_t>(e);
                            }
                        }
                    }
                    e = (e + 1) & 0xFFFF;
                } while (e < g.ld16(g.ld32(poly + 0x10) + 2 * feature + 2));
            }
            if (r <= 0)
                goto miss;
            if (next >= 0)
            {
                feature = static_cast<uint32_t>(next) & 0xFFFF;
                state = 1;
                goto advance;
            }
            // the face is hit
            f[2] = g.ldf(hit + 0x1C);
            copy12(normal, faceNormal(feature));
            f[1] = g.ldf(best);
            f[0] = g.ldf(best + 4);
            f[6] = div_s(f[1], f[0]);
            f[2] = add_s(f[2], f[6]);
            g.stf(hit + 0x1C, f[2]);
            f[4] = g.ldf(delta + 0);
            f[5] = g.ldf(delta + 4);
            f[4] = mul_s(f[4], f[6]);
            f[3] = g.ldf(delta + 8);
            f[5] = mul_s(f[5], f[6]);
            f[2] = g.ldf(pos + 0);
            f[3] = mul_s(f[3], f[6]);
            f[0] = g.ldf(pos + 4);
            f[1] = g.ldf(pos + 8);
            f[2] = add_s(f[2], f[4]);
            f[0] = add_s(f[0], f[5]);
            f[1] = add_s(f[1], f[3]);
            g.stf(pos + 0, f[2]);
            g.stf(pos + 4, f[0]);
            g.stf(pos + 8, f[1]);
            goto found;
        }
        if (state == 1)
        {
            // beside an edge: the cylinder around it
            const uint32_t ed = edge(feature), p0 = lo(ed), p1 = hi(ed), axis = sp + 0xD0;
            f[3] = g.ldf(p1 + 0);
            f[0] = g.ldf(p0 + 0);
            f[3] = sub_s(f[3], f[0]);
            g.stf(axis + 0, f[3]);
            f[0] = g.ldf(p0 + 4);
            f[2] = g.ldf(p1 + 4);
            f[2] = sub_s(f[2], f[0]);
            g.stf(axis + 4, f[2]);
            f[1] = g.ldf(p1 + 8);
            f[0] = g.ldf(p0 + 8);
            f[1] = sub_s(f[1], f[0]);
            g.stf(axis + 8, f[1]);
            f[0] = g.ldf(ed);
            f[3] = mul_s(f[3], f[0]);
            g.stf(axis + 0, f[3]);
            f[0] = g.ldf(ed);
            f[2] = mul_s(f[2], f[0]);
            g.stf(axis + 4, f[2]);
            f[0] = g.ldf(ed);
            f[1] = mul_s(f[1], f[0]);
            g.stf(axis + 8, f[1]);
            f[12] = f[20];
            r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {best, pos, delta, p0, axis, 0, 0}));
            // PS2RECOMP-QUIRK: bltz / blez test only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
            if (r < 0)
                goto miss;
            f[12] = 0.0f;
            if (le_s(f[20], f[12]))
                r = 0;
            f[0] = g.ldf(best);
            if (r > 0 && eq_s(f[0], f[12]))
            {
                // touching the edge already: the normal is the start minus the edge point, made square to the edge
                // (one axis at a time, each using the partly updated vector)
                f[3] = g.ldf(pos + 0);
                f[5] = g.ldf(pos + 4);
                f[6] = g.ldf(pos + 8);
                f[0] = g.ldf(p0 + 0);
                f[3] = sub_s(f[3], f[0]);
                g.stf(normal + 0, f[3]);
                f[0] = g.ldf(p0 + 4);
                f[5] = sub_s(f[5], f[0]);
                g.stf(normal + 4, f[5]);
                f[0] = g.ldf(p0 + 8);
                f[6] = sub_s(f[6], f[0]);
                f[2] = g.ldf(axis + 0);
                f[4] = g.ldf(axis + 4);
                f[0] = mul_s(f[3], f[2]);
                f[8] = g.ldf(axis + 8);
                f[1] = mul_s(f[5], f[4]);
                f[7] = mul_s(f[6], f[8]);
                f[0] = add_s(f[0], f[1]);
                f[0] = add_s(f[0], f[7]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[2], f[0]);
                f[3] = add_s(f[3], f[0]);
                f[2] = mul_s(f[3], f[2]);
                g.stf(normal + 0, f[3]);
                f[1] = add_s(f[2], f[1]);
                f[1] = add_s(f[1], f[7]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[4], f[1]);
                f[5] = add_s(f[5], f[1]);
                f[4] = mul_s(f[5], f[4]);
                g.stf(normal + 4, f[5]);
                f[2] = add_s(f[2], f[4]);
                f[2] = add_s(f[2], f[7]);
                f[2] = neg_s(f[2]);
                f[8] = mul_s(f[8], f[2]);
                f[6] = add_s(f[6], f[8]);
                g.stf(normal + 8, f[6]);
                jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis}); // normalise (f12 = 0)
                goto found;
            }
            // past an end: the plane square to the edge through the end it is moving toward
            const uint32_t cand = sp + 0xB0, other = sp + 0xC0;
            uint32_t nextState = 0, nextFeature;
            f[2] = g.ldf(delta + 0);
            f[6] = g.ldf(axis + 0);
            f[1] = g.ldf(delta + 4);
            f[7] = g.ldf(axis + 4);
            f[2] = mul_s(f[2], f[6]);
            f[0] = g.ldf(delta + 8);
            f[1] = mul_s(f[1], f[7]);
            f[8] = g.ldf(axis + 8);
            f[0] = mul_s(f[0], f[8]);
            f[2] = add_s(f[2], f[1]);
            f[0] = add_s(f[2], f[0]);
            g.stf(cand + 4, f[0]);
            if (lt_s(f[0], f[21])) // toward the first end
            {
                const uint32_t v = lo(ed);
                f[0] = neg_s(f[0]);
                f[1] = g.ldf(pos + 0);
                g.stf(cand + 4, f[0]);
                f[4] = g.ldf(pos + 4);
                f[1] = mul_s(f[6], f[1]);
                f[5] = g.ldf(pos + 8);
                f[4] = mul_s(f[7], f[4]);
                f[0] = g.ldf(v + 0);
                f[5] = mul_s(f[8], f[5]);
                f[2] = g.ldf(v + 4);
                f[0] = mul_s(f[6], f[0]);
                f[3] = g.ldf(v + 8);
                f[2] = mul_s(f[7], f[2]);
                nextFeature = g.ld16(ed + 4);
                f[1] = add_s(f[1], f[4]);
                f[3] = mul_s(f[8], f[3]);
                f[0] = add_s(f[0], f[2]);
                f[1] = add_s(f[1], f[5]);
                f[0] = add_s(f[0], f[3]);
                f[1] = sub_s(f[1], f[0]);
                g.stf(cand + 0, f[1]);
            }
            else // toward the second end
            {
                const uint32_t v = hi(ed);
                f[2] = g.ldf(pos + 0);
                f[1] = g.ldf(pos + 4);
                f[2] = mul_s(f[6], f[2]);
                f[4] = g.ldf(pos + 8);
                f[1] = mul_s(f[7], f[1]);
                nextFeature = g.ld16(ed + 6);
                f[4] = mul_s(f[8], f[4]);
                f[0] = g.ldf(v + 0);
                f[3] = g.ldf(v + 4);
                f[2] = add_s(f[2], f[1]);
                f[0] = mul_s(f[6], f[0]);
                f[1] = g.ldf(v + 8);
                f[3] = mul_s(f[7], f[3]);
                f[1] = mul_s(f[8], f[1]);
                f[2] = add_s(f[2], f[4]);
                f[0] = add_s(f[0], f[3]);
                f[0] = add_s(f[0], f[1]);
                f[0] = sub_s(f[0], f[2]);
                g.stf(cand + 0, f[0]);
            }
            f[10] = g.ldf(cand + 0);
            f[9] = g.ldf(cand + 4);
            int32_t have = le_s(f[10], f[9]) ? 1 : 0; // the end is reached within this move
            // the planes into the two faces beside the edge: face +0xA (axis x normal) and face +8 (normal x axis)
            {
                const uint32_t n = faceNormal(g.ld16(ed + 0xA));
                f[4] = g.ldf(axis + 4);
                f[2] = g.ldf(axis + 8);
                f[3] = g.ldf(axis + 0);
                f[1] = g.ldf(n + 4);
                f[0] = g.ldf(n + 8);
                f[1] = mul_s(f[2], f[1]);
                f[0] = mul_s(f[4], f[0]);
                f[8] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE0, f[8]);
                f[1] = g.ldf(n + 0);
                f[0] = g.ldf(n + 8);
                f[2] = mul_s(f[2], f[1]);
                f[0] = mul_s(f[3], f[0]);
                f[6] = sub_s(f[2], f[0]);
                g.stf(sp + 0xE4, f[6]);
                f[0] = g.ldf(n + 0);
                f[1] = g.ldf(n + 4);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[1]);
                f[5] = sub_s(f[3], f[4]);
                g.stf(sp + 0xE8, f[5]);
                f[0] = g.ldf(delta + 0);
                f[2] = g.ldf(delta + 4);
                f[0] = mul_s(f[0], f[8]);
                f[1] = g.ldf(delta + 8);
                f[2] = mul_s(f[2], f[6]);
                f[1] = mul_s(f[1], f[5]);
                f[0] = add_s(f[0], f[2]);
                f[0] = add_s(f[0], f[1]);
                f[7] = neg_s(f[0]);
                g.stf(other + 4, f[7]);
                if (lt_s(f[21], f[7]))
                {
                    const uint32_t v = lo(ed);
                    f[2] = g.ldf(pos + 0);
                    f[1] = g.ldf(pos + 4);
                    f[2] = mul_s(f[8], f[2]);
                    f[4] = g.ldf(pos + 8);
                    f[1] = mul_s(f[6], f[1]);
                    f[4] = mul_s(f[5], f[4]);
                    f[0] = g.ldf(v + 0);
                    f[3] = g.ldf(v + 4);
                    f[2] = add_s(f[2], f[1]);
                    f[0] = mul_s(f[8], f[0]);
                    f[1] = g.ldf(v + 8);
                    f[3] = mul_s(f[6], f[3]);
                    f[1] = mul_s(f[5], f[1]);
                    f[2] = add_s(f[2], f[4]);
                    f[0] = add_s(f[0], f[3]);
                    f[0] = add_s(f[0], f[1]);
                    f[0] = sub_s(f[2], f[0]);
                    g.stf(other + 0, f[0]);
                    if (le_s(f[0], f[7]))
                    {
                        bool take = have <= 0;
                        if (!take)
                        {
                            f[1] = mul_s(f[10], f[7]);
                            f[0] = mul_s(f[0], f[9]);
                            take = le_s(f[0], f[1]);
                        }
                        if (take)
                        {
                            nextFeature = g.ld16(ed + 0xA);
                            have = 1;
                            copy8(cand, other);
                            nextState = 2;
                        }
                    }
                }
            }
            {
                const uint32_t n = faceNormal(g.ld16(ed + 8));
                f[2] = g.ldf(axis + 8);
                f[4] = g.ldf(axis + 4);
                f[3] = g.ldf(axis + 0);
                f[1] = g.ldf(n + 8);
                f[0] = g.ldf(n + 4);
                f[1] = mul_s(f[1], f[4]);
                f[0] = mul_s(f[0], f[2]);
                f[7] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE0, f[7]);
                f[1] = g.ldf(n + 0);
                f[0] = g.ldf(n + 8);
                f[1] = mul_s(f[1], f[2]);
                f[0] = mul_s(f[0], f[3]);
                f[6] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE4, f[6]);
                f[1] = g.ldf(n + 4);
                f[0] = g.ldf(n + 0);
                f[1] = mul_s(f[1], f[3]);
                f[0] = mul_s(f[0], f[4]);
                f[5] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE8, f[5]);
                f[0] = g.ldf(delta + 0);
                f[2] = g.ldf(delta + 4);
                f[0] = mul_s(f[0], f[7]);
                f[1] = g.ldf(delta + 8);
                f[2] = mul_s(f[2], f[6]);
                f[1] = mul_s(f[1], f[5]);
                f[0] = add_s(f[0], f[2]);
                f[0] = add_s(f[0], f[1]);
                f[8] = neg_s(f[0]);
                g.stf(other + 4, f[8]);
                if (lt_s(f[21], f[8]))
                {
                    const uint32_t v = lo(ed);
                    f[2] = g.ldf(pos + 0);
                    f[1] = g.ldf(pos + 4);
                    f[2] = mul_s(f[7], f[2]);
                    f[4] = g.ldf(pos + 8);
                    f[1] = mul_s(f[6], f[1]);
                    f[4] = mul_s(f[5], f[4]);
                    f[0] = g.ldf(v + 0);
                    f[3] = g.ldf(v + 4);
                    f[2] = add_s(f[2], f[1]);
                    f[0] = mul_s(f[7], f[0]);
                    f[1] = g.ldf(v + 8);
                    f[3] = mul_s(f[6], f[3]);
                    f[1] = mul_s(f[5], f[1]);
                    f[2] = add_s(f[2], f[4]);
                    f[0] = add_s(f[0], f[3]);
                    f[0] = add_s(f[0], f[1]);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(other + 0, f[2]);
                    if (le_s(f[2], f[8]))
                    {
                        bool take = have <= 0;
                        if (!take)
                        {
                            f[1] = g.ldf(cand + 0);
                            f[0] = g.ldf(cand + 4);
                            f[1] = mul_s(f[1], f[8]);
                            f[0] = mul_s(f[2], f[0]);
                            take = le_s(f[0], f[1]);
                        }
                        if (take)
                        {
                            nextFeature = g.ld16(ed + 8);
                            have = 1;
                            copy8(cand, other);
                            nextState = 2;
                        }
                    }
                }
            }
            f[3] = g.ldf(best);
            f[2] = g.ldf(best + 4);
            bool hitEdge = r > 0;
            if (hitEdge && have > 0)
            {
                f[1] = g.ldf(cand + 0);
                f[0] = g.ldf(cand + 4);
                f[1] = mul_s(f[1], f[2]);
                f[0] = mul_s(f[3], f[0]);
                hitEdge = le_s(f[0], f[1]); // the cylinder is reached before the feature changes
            }
            if (hitEdge)
            {
                f[6] = div_s(f[3], f[2]);
                f[0] = g.ldf(hit + 0x1C);
                f[0] = add_s(f[0], f[6]);
                g.stf(hit + 0x1C, f[0]);
                f[1] = g.ldf(delta + 0);
                f[2] = g.ldf(delta + 4);
                f[1] = mul_s(f[1], f[6]);
                f[0] = g.ldf(delta + 8);
                f[2] = mul_s(f[2], f[6]);
                f[5] = g.ldf(pos + 0);
                f[0] = mul_s(f[0], f[6]);
                f[4] = g.ldf(pos + 4);
                f[6] = g.ldf(pos + 8);
                f[5] = add_s(f[5], f[1]);
                f[4] = add_s(f[4], f[2]);
                f[6] = add_s(f[6], f[0]);
                g.stf(pos + 0, f[5]);
                g.stf(pos + 4, f[4]);
                g.stf(pos + 8, f[6]);
                // the normal: the centre minus the edge point, made square to the edge as above, over the radius
                const uint32_t v = lo(ed);
                f[0] = g.ldf(v + 0);
                f[5] = sub_s(f[5], f[0]);
                g.stf(normal + 0, f[5]);
                f[0] = g.ldf(v + 4);
                f[4] = sub_s(f[4], f[0]);
                g.stf(normal + 4, f[4]);
                f[0] = g.ldf(v + 8);
                f[6] = sub_s(f[6], f[0]);
                f[2] = g.ldf(axis + 0);
                f[3] = g.ldf(axis + 4);
                f[0] = mul_s(f[5], f[2]);
                f[8] = g.ldf(axis + 8);
                f[1] = mul_s(f[4], f[3]);
                f[7] = mul_s(f[6], f[8]);
                f[0] = add_s(f[0], f[1]);
                f[0] = add_s(f[0], f[7]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[2], f[0]);
                f[5] = add_s(f[5], f[0]);
                f[2] = mul_s(f[5], f[2]);
                f[1] = add_s(f[2], f[1]);
                f[1] = add_s(f[1], f[7]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[3], f[1]);
                f[4] = add_s(f[4], f[1]);
                f[3] = mul_s(f[4], f[3]);
                f[2] = add_s(f[2], f[3]);
                f[2] = add_s(f[2], f[7]);
                f[2] = neg_s(f[2]);
                f[8] = mul_s(f[8], f[2]);
                f[6] = add_s(f[6], f[8]);
                f[0] = div_s(f[22], f[20]);
                f[6] = mul_s(f[6], f[0]);
                f[5] = mul_s(f[5], f[0]);
                f[4] = mul_s(f[4], f[0]);
                g.stf(normal + 8, f[6]);
                g.stf(normal + 0, f[5]);
                g.stf(normal + 4, f[4]);
                goto found;
            }
            if (have <= 0)
                goto miss;
            copy8(best, cand);
            feature = nextFeature & 0xFFFF;
            state = nextState;
            goto advance;
        }
        {
            // at a vertex: the sphere against the point
            const uint32_t v = vertex(feature);
            f[12] = f[20];
            r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA9B8u, {best, pos, delta, v}));
            // PS2RECOMP-QUIRK: bltz / blez test only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
            if (r < 0)
                goto miss;
            f[1] = 0.0f;
            if (le_s(f[20], f[1]))
                r = 0;
            f[0] = g.ldf(best);
            if (r > 0 && eq_s(f[0], f[1])) // touching the vertex already: the normal points from it to the centre
            {
                const uint32_t w = vertex(feature);
                f[1] = g.ldf(pos + 0);
                f[2] = g.ldf(pos + 4);
                f[0] = g.ldf(w + 0);
                f[3] = g.ldf(pos + 8);
                f[1] = sub_s(f[1], f[0]);
                g.stf(normal + 0, f[1]);
                f[0] = g.ldf(w + 4);
                f[2] = sub_s(f[2], f[0]);
                g.stf(normal + 4, f[2]);
                f[0] = g.ldf(w + 8);
                f[3] = sub_s(f[3], f[0]);
                g.stf(normal + 8, f[3]);
                f[12] = 1.0f;
                jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, w}); // normalise
                goto found;
            }
            // the vertex's edges: the planes square to each edge through the vertex
            int32_t next = -1;
            const uint32_t run = g.ld32(poly + 8) + 2 * feature;
            uint32_t k = g.ld16(run);
            if (k < g.ld16(run + 2))
            {
                f[9] = 0.0f;
                do
                {
                    const uint32_t slot = g.ld32(poly + 0x18) + 2 * k;
                    const uint32_t ed = edge(g.ld16(slot)), p0 = lo(ed), p1 = hi(ed);
                    f[3] = g.ldf(p1 + 0);
                    f[0] = g.ldf(p0 + 0);
                    f[3] = sub_s(f[3], f[0]);
                    g.stf(sp + 0xA0, f[3]);
                    f[0] = g.ldf(p0 + 4);
                    f[2] = g.ldf(p1 + 4);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(sp + 0xA4, f[2]);
                    f[1] = g.ldf(p1 + 8);
                    f[0] = g.ldf(p0 + 8);
                    f[1] = sub_s(f[1], f[0]);
                    g.stf(sp + 0xA8, f[1]);
                    f[0] = g.ldf(ed);
                    f[7] = mul_s(f[3], f[0]);
                    g.stf(sp + 0xA0, f[7]);
                    f[0] = g.ldf(ed);
                    f[6] = mul_s(f[2], f[0]);
                    g.stf(sp + 0xA4, f[6]);
                    f[0] = g.ldf(ed);
                    f[5] = mul_s(f[1], f[0]);
                    g.stf(sp + 0xA8, f[5]);
                    f[0] = g.ldf(delta + 0);
                    f[2] = g.ldf(delta + 4);
                    f[0] = mul_s(f[7], f[0]);
                    f[1] = g.ldf(delta + 8);
                    f[2] = mul_s(f[6], f[2]);
                    f[1] = mul_s(f[5], f[1]);
                    f[0] = add_s(f[0], f[2]);
                    f[8] = add_s(f[0], f[1]);
                    g.stf(sp + 0x94, f[8]);
                    if (lt_s(f[9], f[8])) // moving along the edge
                    {
                        f[2] = g.ldf(pos + 0);
                        f[1] = g.ldf(pos + 4);
                        f[2] = mul_s(f[2], f[7]);
                        f[4] = g.ldf(pos + 8);
                        f[1] = mul_s(f[1], f[6]);
                        f[4] = mul_s(f[4], f[5]);
                        f[0] = g.ldf(p0 + 0);
                        f[2] = add_s(f[2], f[1]);
                        f[3] = g.ldf(p0 + 4);
                        f[0] = mul_s(f[0], f[7]);
                        f[1] = g.ldf(p0 + 8);
                        f[3] = mul_s(f[3], f[6]);
                        f[1] = mul_s(f[1], f[5]);
                        f[2] = add_s(f[2], f[4]);
                        f[0] = add_s(f[0], f[3]);
                        f[0] = add_s(f[0], f[1]);
                        f[2] = sub_s(f[0], f[2]);
                        g.stf(sp + 0x90, f[2]);
                        if (le_s(f[2], f[8])) // within this move
                        {
                            bool take = r <= 0;
                            f[1] = g.ldf(best);
                            if (!take)
                            {
                                f[0] = g.ldf(best + 4);
                                f[1] = mul_s(f[1], f[8]);
                                f[0] = mul_s(f[2], f[0]);
                                take = le_s(f[0], f[1]);
                            }
                            if (take)
                            {
                                next = static_cast<int32_t>(g.ld16(slot));
                                r = 1;
                                copy8(best, sp + 0x90);
                            }
                        }
                    }
                    k = (k + 1) & 0xFFFF;
                } while (k < g.ld16(g.ld32(poly + 8) + 2 * feature + 2));
            }
            if (r <= 0)
                goto miss;
            if (next >= 0)
            {
                feature = static_cast<uint32_t>(next) & 0xFFFF;
                state = 1;
                goto advance;
            }
            // the vertex is hit: the normal from it to the centre, over the radius
            f[2] = g.ldf(best);
            f[1] = g.ldf(best + 4);
            f[0] = g.ldf(hit + 0x1C);
            f[6] = div_s(f[2], f[1]);
            f[0] = add_s(f[0], f[6]);
            g.stf(hit + 0x1C, f[0]);
            f[1] = g.ldf(delta + 0);
            f[5] = g.ldf(delta + 4);
            f[1] = mul_s(f[1], f[6]);
            f[0] = g.ldf(delta + 8);
            f[5] = mul_s(f[5], f[6]);
            f[4] = g.ldf(pos + 0);
            f[0] = mul_s(f[0], f[6]);
            f[3] = g.ldf(pos + 4);
            f[2] = g.ldf(pos + 8);
            f[4] = add_s(f[4], f[1]);
            f[3] = add_s(f[3], f[5]);
            f[2] = add_s(f[2], f[0]);
            g.stf(pos + 0, f[4]);
            g.stf(pos + 4, f[3]);
            g.stf(pos + 8, f[2]);
            const uint32_t w = vertex(feature);
            f[0] = g.ldf(w + 0);
            f[4] = sub_s(f[4], f[0]);
            g.stf(normal + 0, f[4]);
            f[0] = g.ldf(w + 4);
            f[3] = sub_s(f[3], f[0]);
            g.stf(normal + 4, f[3]);
            f[0] = g.ldf(w + 8);
            f[2] = sub_s(f[2], f[0]);
            f[1] = div_s(f[22], f[20]);
            f[2] = mul_s(f[2], f[1]);
            f[4] = mul_s(f[4], f[1]);
            f[3] = mul_s(f[3], f[1]);
            g.stf(normal + 8, f[2]);
            g.stf(normal + 0, f[4]);
            g.stf(normal + 4, f[3]);
            goto found;
        }

    advance:
        // move to the crossing, add its fraction, and step again
        f[2] = g.ldf(best);
        f[1] = g.ldf(best + 4);
        f[0] = g.ldf(hit + 0x1C);
        f[6] = div_s(f[2], f[1]);
        f[0] = add_s(f[0], f[6]);
        g.stf(hit + 0x1C, f[0]);
        f[1] = g.ldf(delta + 0);
        f[2] = g.ldf(delta + 4);
        f[1] = mul_s(f[1], f[6]);
        f[0] = g.ldf(delta + 8);
        f[2] = mul_s(f[2], f[6]);
        f[3] = g.ldf(pos + 0);
        f[0] = mul_s(f[0], f[6]);
        f[4] = g.ldf(pos + 4);
        f[5] = g.ldf(pos + 8);
        f[3] = add_s(f[3], f[1]);
        f[4] = add_s(f[4], f[2]);
        f[5] = add_s(f[5], f[0]);
        g.stf(pos + 0, f[3]);
        g.stf(pos + 4, f[4]);
        g.stf(pos + 8, f[5]);
        f[1] = g.ldf(end + 0);
        f[2] = g.ldf(end + 4);
        f[1] = sub_s(f[1], f[3]);
        f[0] = g.ldf(end + 8);
        f[2] = sub_s(f[2], f[4]);
        f[0] = sub_s(f[0], f[5]);
        g.stf(delta + 0, f[1]);
        g.stf(delta + 4, f[2]);
        steps = (steps - 1) & 0xFFFF;
        g.stf(delta + 8, f[0]);
        if (steps == 0)
            goto miss;
    }

    found:
    copy12(hit + 4, pos);
    copy12(hit + 0x10, normal);
    ret(ctx, 1);
    goto out;
    miss:
    ret(ctx, 0);
    out:
    f[20] = saved20;
    f[21] = saved21;
    f[22] = saved22;
}
