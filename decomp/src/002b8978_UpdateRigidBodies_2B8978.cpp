// 0x2B8978 UpdateRigidBodies_2B8978(bodies, &inertias, &outs, invMass, mass, inertiaPos, vel, flags, f12 dt):
// the 64-bit arguments are stored whole, and the low words are used, except that mass's high word is the list (+0
// indices, +4 count). First, for each listed body: its world inertia goes into inertias +0 [i] (0x30 each). That
// is TransformInertiaByTranspose_2B86D0 from mass and inertiaPos when the flag's bit 1 is set, else a diagonal of
// mass +0x2C, with +0xC from mass +0xC. With bit 1 set, the spin (vel +0x10, 0x20 per body) also gets the
// gyroscopic correction: the inverse world inertia (from invMass) times the spin, crossed with the spin. When the
// step is not tiny it is scaled through a square-root factor, and then added to bodies +0x10. Then inertias +4 and
// outs +4 = the count. Each out (outs +0, 0x20 apart) = vel / dt + body x the scale squared, and the spin part =
// vel spin / dt + P x body spin, where P is the world inertia times itself. v0 is left at the list and f0 at the
// last product.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B8978, UpdateRigidBodies_2B8978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inertiasAt = arg(ctx, 1), outsAt = arg(ctx, 2);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1F0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.stu64(at(0x20), reg64(ctx, 8));
    g.stu64(at(0), reg64(ctx, 4));
    g.st32(at(0x100), outsAt);
    g.stu64(at(0x10), reg64(ctx, 7));
    g.stu64(at(0x30), reg64(ctx, 9));
    g.stu64(at(0x40), reg64(ctx, 10));
    g.stu64(at(0x50), reg64(ctx, 11));
    const uint32_t bodies = g.ld32(at(0)), invMass = g.ld32(at(0x10)), mass = g.ld32(at(0x20)), list = g.ld32(at(0x24));
    const uint32_t inertiaPos = g.ld32(at(0x30)), vel = g.ld32(at(0x40)), flags = g.ld32(at(0x50));
    auto index = [&](uint32_t i) { return g.ld32(g.ld32(list) + 4 * i); };
    auto flagged = [&](uint32_t idx) { return (g.ld32(flags + 4 * idx) & 2) != 0; };
    if (g.ld32(list + 4) != 0)
    {
        g.st32(at(0x104), mass);
        g.st32(at(0x108), vel);
        g.st32(at(0x10C), invMass);
        uint32_t i = 0;
        do
        {
            const uint32_t idx = index(i), inertia = g.ld32(inertiasAt) + 0x30 * i;
            float scale;
            if (flagged(idx))
            {
                call(rdram, ctx, runtime, 0x2B86D0u, {inertia, mass + idx * 0x30, inertiaPos + idx * 64});
                scale = g.ldf(mass + idx * 0x30 + 0xC);
            }
            else // a diagonal of +0x2C
            {
                const uint32_t from = mass + idx * 0x30;
                const float d = g.ldf(from + 0x2C);
                g.st32(inertia + 4, 0);
                g.stf(inertia, d);
                g.st32(inertia + 8, 0);
                g.st32(inertia + 0x10, 0);
                g.st32(inertia + 0x18, 0);
                g.stf(inertia + 0x14, d);
                g.st32(inertia + 0x20, 0);
                g.stf(inertia + 0x28, d);
                g.st32(inertia + 0x24, 0);
                scale = g.ldf(from + 0xC);
            }
            g.stf(inertia + 0xC, scale);
            ctx->f[0] = scale;
            if (flagged(idx)) // the gyroscopic correction
            {
                const uint32_t m = at(0x80), spin = vel + idx * 32 + 0x10;
                call(rdram, ctx, runtime, 0x2B86D0u, {m, invMass + idx * 0x30, inertiaPos + idx * 64});
                auto through = [&](uint32_t c) { // (w0 M0c + w1 M1c) + w2 M2c
                    const float a = FPU_MUL_S(g.ldf(spin), g.ldf(m + c));
                    const float b = FPU_MUL_S(g.ldf(spin + 4), g.ldf(m + 0x10 + c));
                    return FPU_ADD_S(FPU_ADD_S(a, b), FPU_MUL_S(g.ldf(spin + 8), g.ldf(m + 0x20 + c)));
                };
                const float l0 = through(0), l1 = through(4), l2 = through(8);
                g.stf(at(0x70), l0);
                g.stf(at(0x74), l1);
                g.stf(at(0x78), l2);
                const float w0 = g.ldf(spin), w1 = g.ldf(spin + 4), w2 = g.ldf(spin + 8);
                const float c0 = FPU_SUB_S(FPU_MUL_S(l1, w2), FPU_MUL_S(l2, w1));
                const float c1 = FPU_SUB_S(FPU_MUL_S(l2, w0), FPU_MUL_S(l0, w2));
                const float c2 = FPU_SUB_S(FPU_MUL_S(l0, w1), FPU_MUL_S(l1, w0));
                g.stf(at(0x60), c0);
                g.stf(at(0x64), c1);
                g.stf(at(0x68), c2);
                const float crossSq2 = FPU_ADD_S(FPU_MUL_S(c0, c0), FPU_MUL_S(c1, c1));
                const float crossSq = FPU_ADD_S(crossSq2, FPU_MUL_S(c2, c2));
                ctx->f[0] = crossSq2;
                const float tiny = asFloat(0x00800000u); // the smallest normal float
                if (setCC(ctx, FPU_C_LT_S(tiny, crossSq)))
                {
                    const float spinSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(w0, w0), FPU_MUL_S(w1, w1)), FPU_MUL_S(w2, w2));
                    ctx->f[0] = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(spinSq, FPU_SQRT_S(crossSq)), dt), dt);
                    const float step = FPU_MUL_S(ctx->f[0], 0.25f);
                    if (setCC(ctx, FPU_C_LT_S(tiny, step)))
                    {
                        const float lw01 = FPU_ADD_S(FPU_MUL_S(l0, w0), FPU_MUL_S(l1, w1));
                        const float energy = FPU_ADD_S(lw01, FPU_MUL_S(l2, w2));
                        const float half = FPU_MUL_S(energy, 0.5f);
                        const float root = FPU_SQRT_S(FPU_DIV_S(FPU_ADD_S(half, step), half));
                        const float b0 = through(0), b1 = through(4);
                        g.stf(at(0xB0), b0);
                        g.stf(at(0xB4), b1);
                        const float b2 = through(8);
                        const float k = FPU_DIV_S(FPU_SUB_S(1.0f, root), dt);
                        const float e2 = FPU_ADD_S(c2, FPU_MUL_S(b2, k)), e0 = FPU_ADD_S(c0, FPU_MUL_S(b0, k));
                        const float e1 = FPU_ADD_S(c1, FPU_MUL_S(b1, k));
                        g.stf(at(0xB8), e2);
                        g.stf(at(0xB0), e0);
                        g.stf(at(0xB4), e1);
                        const float inv = FPU_DIV_S(1.0f, root);
                        g.stf(at(0x68), FPU_MUL_S(e2, inv));
                        g.stf(at(0x60), FPU_MUL_S(e0, inv));
                        g.stf(at(0x64), FPU_MUL_S(e1, inv));
                        ctx->f[0] = k;
                    }
                    const uint32_t body = bodies + idx * 32;
                    for (uint32_t o = 0; o < 12; o += 4)
                    {
                        ctx->f[0] = g.ldf(at(0x60) + o);
                        g.stf(body + 0x10 + o, FPU_ADD_S(g.ldf(body + 0x10 + o), ctx->f[0]));
                    }
                }
            }
            ++i;
        } while (i != g.ld32(list + 4));
    }
    const float invDt = FPU_DIV_S(1.0f, dt);
    ctx->f[0] = 1.0f;
    g.st32(inertiasAt + 4, g.ld32(list + 4));
    if (g.ld32(list + 4) != 0)
    {
        const uint32_t rows = at(0xC0), row = at(0xF0), scaleAt = at(0xCC);
        uint32_t i = 0;
        do
        {
            const uint32_t m = g.ld32(inertiasAt) + 0x30 * i;
            g.stf(scaleAt, FPU_MUL_S(g.ldf(m + 0xC), g.ldf(m + 0xC)));
            const uint32_t idx = index(i);
            for (uint32_t r = 0; r < 3; ++r) // P's row r: (m[c] R0 + m[4 + c] R1) + m[8 + c] R2, R = the matrix's row r
            {
                const uint32_t R = m + 0x10 * r;
                for (uint32_t c = 0; c < 12; c += 4)
                    g.stf(row + c, FPU_MUL_S(g.ldf(m + c), g.ldf(R)));
                for (uint32_t k = 1; k < 3; ++k)
                    for (uint32_t c = 0; c < 12; c += 4)
                    {
                        const float term = FPU_MUL_S(g.ldf(m + 0x10 * k + c), g.ldf(R + 4 * k));
                        g.stf(row + c, FPU_ADD_S(g.ldf(row + c), term));
                    }
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(rows + 0x10 * r + o, g.ld32(row + o));
            }
            const uint32_t out = g.ld32(outsAt) + 0x20 * i, v = vel + idx * 32, b = bodies + idx * 32;
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(out + o, FPU_ADD_S(FPU_MUL_S(invDt, g.ldf(v + o)), FPU_MUL_S(g.ldf(b + o), g.ldf(scaleAt))));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(out + 0x10 + o, FPU_MUL_S(invDt, g.ldf(v + 0x10 + o)));
            for (uint32_t k = 0; k < 3; ++k)
                for (uint32_t c = 0; c < 12; c += 4)
                {
                    ctx->f[0] = FPU_MUL_S(g.ldf(b + 0x10 + 4 * k), g.ldf(rows + 0x10 * k + c));
                    g.stf(out + 0x10 + c, FPU_ADD_S(g.ldf(out + 0x10 + c), ctx->f[0]));
                }
            ++i;
        } while (i != g.ld32(list + 4));
    }
    g.st32(outsAt + 4, g.ld32(list + 4));
    setReg(ctx, 2, list);
    retVoid(ctx);
}
