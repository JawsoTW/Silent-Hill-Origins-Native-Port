// 0x2D3F90 SweepTriangle(tri, from, to, hit): sweeps a sphere of radius tri+0x4C from from to to against the
// triangle tri (points +0 / +0x10 / +0x20, in its own space with the face at z = 0). Returns 1 on a hit and
// fills hit: +0 tri, +4 the contact position, +0x10 the push-out normal, +0x1C the distance travelled.
// - Both ends beyond the radius on the same side: 0.
// - The start beyond the radius: the point where the path meets the plane z = +-radius; when it is inside all
//   three edges (0x2D3E88(p, t0, t1, t2), (p, t1, t0, t2), (p, t2, t0, t1)) that is the hit, with the normal
//   (0, 0, +-1) and the distance t * |to - from|.
// - The start within the radius and inside all three edges: a hit at from, distance 0, the normal -dir
//   normalized (0x2B4830).
// - Otherwise each edge is tested by 0x2D3C50(contact, from, dir, a, b, radius) (frame +0x50 / +0x5C / +0x68,
//   fractions +0x80..+0x88); the smallest fraction is picked as in 0x2D3020 (the indices go to +0x90..+0x98).
//   Above 1: 0. Exactly 0: a hit at from with the normal -dir. Else the hit is from + dir * t, the distance
//   t * |dir| and the normal (hit - contact) normalized.
// 0x110-byte frame: from +0, to +0x10, the plane point +0x20, dir +0x30, the normal +0x40, ra +0xA0,
// s4..s0 +0xB0..+0xF0, f20 +0x100, f21 +0x108.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
}

PS2X_DECOMP(0x2D3F90, SweepTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t triReg = reg64(ctx, 4);
    const uint32_t tri = static_cast<uint32_t>(triReg);
    const uint32_t fromArg = reg(ctx, 5), toArg = reg(ctx, 6);
    const uint64_t hitReg = reg64(ctx, 7);
    const uint32_t hit = static_cast<uint32_t>(hitReg);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u}; // s0..s4
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0xA0u, reg64(ctx, 31));
    g.stf(sp + 0x108u, ctx->f[21]);
    g.stf(sp + 0x100u, ctx->f[20]);
    setReg64(ctx, 17, triReg);
    setReg64(ctx, 20, hitReg);
    const uint32_t p0 = tri, p1 = tri + 0x10u, p2 = tri + 0x20u;

    copy12(g, sp, fromArg);
    copy12(g, sp + 0x10u, toArg);
    const float radius = g.ldf(tri + 0x4Cu);
    ctx->f[21] = radius;
    bool done = false;
    uint64_t result = 0;
    {
        const float fz = g.ldf(sp + 8u), tz = g.ldf(sp + 0x18u);
        if (lt_s(radius, abs_s(fz)) && lt_s(radius, abs_s(tz)) && lt_s(0.0f, mul_s(fz, tz)))
        {
            // Both ends beyond the radius on the same side.
            ctx->f[0] = 0.0f;
            done = true;
        }
    }
    setReg(ctx, 16, p1);
    setReg(ctx, 18, p2);

    const auto edgeTest = [&](uint32_t p) {
        const uint32_t sets[3][3] = {{p0, p1, p2}, {p1, p0, p2}, {p2, p0, p1}};
        for (const auto &s : sets)
        {
            setReg(ctx, 4, p);
            setReg(ctx, 5, s[0]);
            setReg(ctx, 6, s[1]);
            setReg(ctx, 7, s[2]);
            call(rdram, ctx, runtime, 0x2D3E88u);
            if (reg64(ctx, 2) == 0)
                return false;
        }
        return true;
    };
    const auto pushBack = [&](float distance) {
        // The normal is -dir normalized; the hit is at from.
        setReg(ctx, 4, sp + 0x40u);
        setReg(ctx, 5, sp + 0x30u);
        call(rdram, ctx, runtime, 0x2B4830u);
        const float x = neg_s(g.ldf(sp + 0x40u)), y = neg_s(g.ldf(sp + 0x44u)), z = neg_s(g.ldf(sp + 0x48u));
        g.stf(sp + 0x40u, x);
        g.stf(sp + 0x44u, y);
        g.stf(sp + 0x48u, z);
        ctx->f[0] = z;
        g.stf(hit + 0x1Cu, distance);
        copy12(g, hit + 4u, sp);
    };

    if (!done)
    {
        const float fx = g.ldf(sp), fy = g.ldf(sp + 4u), fz = g.ldf(sp + 8u);
        const float dx = sub_s(g.ldf(sp + 0x10u), fx), dy = sub_s(g.ldf(sp + 0x14u), fy);
        const float dz = sub_s(g.ldf(sp + 0x18u), fz);
        g.stf(sp + 0x30u, dx);
        g.stf(sp + 0x34u, dy);
        g.stf(sp + 0x38u, dz);
        g.st32(hit, tri);
        bool faceHit = false;
        if (lt_s(radius, abs_s(fz)))
        {
            // The start is beyond the radius: where the path meets the plane z = +-radius.
            const float side = lt_s(fz, 0.0f) ? neg_s(radius) : radius;
            const float t = div_s(sub_s(side, fz), dz);
            ctx->f[20] = t;
            g.stf(sp + 0x20u, add_s(fx, mul_s(dx, t)));
            g.stf(sp + 0x24u, add_s(fy, mul_s(dy, t)));
            g.stf(sp + 0x28u, add_s(fz, mul_s(dz, t)));
            if (edgeTest(sp + 0x20u))
            {
                g.st32(sp + 0x40u, 0);
                const float nz = lt_s(g.ldf(sp + 8u), g.ldf(sp + 0x40u)) ? -1.0f : 1.0f;
                g.st32(sp + 0x44u, 0);
                const float ex = g.ldf(sp + 0x30u), ey = g.ldf(sp + 0x34u), ez = g.ldf(sp + 0x38u);
                g.stf(sp + 0x48u, nz);
                const float length = sqrt_s(add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez)));
                ctx->f[0] = mul_s(ctx->f[20], length);
                g.stf(hit + 0x1Cu, ctx->f[0]);
                copy12(g, hit + 4u, sp + 0x20u);
                faceHit = true;
            }
        }
        else if (edgeTest(sp))
        {
            pushBack(0.0f);
            faceHit = true;
        }

        if (faceHit)
        {
            result = 1;
        }
        else
        {
            // The edges.
            const uint32_t dir = sp + 0x30u;
            setReg(ctx, 19, dir);
            const uint32_t edges[3][2] = {{p0, p1}, {p1, p2}, {p2, p0}};
            for (uint32_t e = 0; e < 3u; ++e)
            {
                setReg(ctx, 4, sp + 0x50u + e * 0xCu);
                setReg(ctx, 5, sp);
                setReg(ctx, 6, dir);
                setReg(ctx, 7, edges[e][0]);
                setReg(ctx, 8, edges[e][1]);
                ctx->f[12] = ctx->f[21];
                call(rdram, ctx, runtime, 0x2D3C50u);
                g.stf(sp + 0x80u + e * 4u, ctx->f[0]);
            }
            const float a = g.ldf(sp + 0x80u), b = g.ldf(sp + 0x84u), c = ctx->f[0];
            uint32_t code = lt_s(b, a) ? 0x10u : 0u;
            if (lt_s(c, a))
                code |= 8u;
            if (lt_s(c, b))
                code |= 4u;
            const uint32_t minIdx = (0x21312300u >> code) & 3u;
            const uint32_t maxIdx = (0x00321312u >> code) & 3u;
            const uint32_t midIdx = (0x12300321u >> code) & 3u;
            ctx->f[0] = 1.0f;
            const float t = g.ldf(sp + 0x80u + minIdx * 4u);
            g.st32(sp + 0x98u, maxIdx);
            g.st32(sp + 0x94u, midIdx);
            g.st32(sp + 0x90u, minIdx);
            if (le_s(t, 1.0f))
            {
                result = 1;
                ctx->f[20] = 0.0f;
                setReg(ctx, 6, code);
                setReg(ctx, 7, minIdx);
                if (eq_s(t, 0.0f))
                {
                    pushBack(ctx->f[20]);
                }
                else
                {
                    const float ex = g.ldf(sp + 0x30u), ey = g.ldf(sp + 0x34u), ez = g.ldf(sp + 0x38u);
                    const float length = sqrt_s(add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez)));
                    g.stf(hit + 0x1Cu, mul_s(t, length));
                    const float mx = mul_s(ex, t), mz = mul_s(ez, t);
                    const float hx0 = g.ldf(sp);
                    const float my = mul_s(ey, t);
                    const float hx = add_s(hx0, mx), hy = add_s(g.ldf(sp + 4u), my), hz = add_s(g.ldf(sp + 8u), mz);
                    g.stf(hit + 4u, hx);
                    g.stf(hit + 8u, hy);
                    g.stf(hit + 0xCu, hz);
                    const uint32_t contact = sp + 0x50u + minIdx * 0xCu;
                    g.stf(sp + 0x40u, sub_s(hx, g.ldf(contact)));
                    g.stf(sp + 0x44u, sub_s(hy, g.ldf(contact + 4u)));
                    g.stf(sp + 0x48u, sub_s(hz, g.ldf(contact + 8u)));
                    setReg(ctx, 4, sp + 0x40u);
                    setReg(ctx, 5, sp + 0x40u);
                    call(rdram, ctx, runtime, 0x2B4830u);
                }
            }
        }
        if (result != 0)
            copy12(g, hit + 0x10u, sp + 0x40u);
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 5; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0xA0u));
    ctx->f[21] = g.ldf(sp + 0x108u);
    ctx->f[20] = g.ldf(sp + 0x100u);
    retVoid(ctx);
}
