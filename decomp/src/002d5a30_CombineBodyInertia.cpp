// 0x2D5A30 CombineBodyInertia(bodies, count, inertiaOut, centerOut, keepCenter): the total mass, centre of mass and
// inertia of count bodies (0x60 bytes each). Returns the total mass in f0.
//   Three work arrays come from the alloc hook (0x730FC8 +0x108, tag 0x10900): centres (0xC each), masses (4) and
//   local inertias (0x1C). 0x2A9380(body, &inertia[i], &centre[i]) gives each body's mass (stored in masses[i]).
//   Unless keepCenter, centerOut is zeroed first, gets the mass-weighted sum of the centres and is divided by the
//   total (times 1 / total); with keepCenter set it is left as given and used as it is.
//   A total at or below FLT_MIN (also no bodies): inertiaOut gets +0/+4/+8/+0x18 = 1.0f and +0xC/+0x10/+0x14 = 0,
//   and 0 is returned (read back from +0xC).
//   Otherwise each body with a mass above 0: 0x2B3020(&local, inertia[i]) unpacks its inertia, 0x2D5790(&world,
//   &local, body) turns it, and the sum on the stack gets world * (mass / total) plus the parallel-axis term
//   P * (-mass / total), P = {-dy*dy - dz*dz, dx*dy, dx*dz; dx*dy, -dx*dx - dz*dz, dy*dz; dx*dz, dy*dz,
//   -dy*dy - dx*dx}, d = centre[i] - centerOut. 0x2B4030(inertiaOut, &sum) stores the sum.
//   The arrays go back through the free hook (+0x10C) in the order they were made.
// The game runs the first loop two bodies at a time (one body first when the count is odd); the count is a full
// 32-bit value compared unsigned (only counts below 0x80000000 are meant).
// 0x1A0-byte frame: the sum +0 (3x3, packed), local +0x30, world +0x60, P +0x90, d +0xC0, the arguments +0xD0..+0xDC,
// the arrays +0xE0 / +0xE4 / +0xE8, ra +0xF0, fp, s7..s0 +0x100..+0x180, f20 / f21 +0x190 / +0x198.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D5A30, CombineBodyInertia, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bodies = reg(ctx, 4), count = reg(ctx, 5), inertiaOut = reg(ctx, 6), center = reg(ctx, 7);
    const uint32_t keepCenter = reg(ctx, 8);
    Frame f(ctx, 0x1A0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x180, 0x170, 0x160, 0x150, 0x140, 0x130, 0x120, 0x110}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x100u, saved[16]);
    g.st64(sp + 0x108u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xF0u, ra);
    const float f20 = ctx->f[20], f21 = ctx->f[21];
    g.stf(sp + 0x190u, f20);
    g.stf(sp + 0x198u, f21);
    g.st32(sp + 0xD0u, bodies);
    g.st32(sp + 0xD4u, count);
    g.st32(sp + 0xD8u, inertiaOut);
    g.st32(sp + 0xDCu, keepCenter);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc, +0x10C free
    const auto alloc = [&](uint32_t size) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x10900u);
        return fn(g.ld32(kHooks + 0x108u));
    };
    if (keepCenter == 0)
    {
        g.stf(center + 8u, 0.0f);
        g.stf(center + 4u, 0.0f);
        g.stf(center, 0.0f);
    }
    for (uint32_t i = 0; i < 9; ++i)
        g.stf(sp + i * 4u, 0.0f);
    setReg(ctx, 3, 0x730000u); // v1
    const uint32_t centres = alloc(count * 0xCu);
    g.st32(sp + 0xE0u, centres);
    const uint32_t masses = alloc(count << 2);
    g.st32(sp + 0xE4u, masses);
    const uint32_t inertias = alloc(count * 0x1Cu);
    g.st32(sp + 0xE8u, inertias);

    float total = 0.0f;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t c = centres + i * 0xCu;
        setReg(ctx, 4, bodies + i * 0x60u);
        setReg(ctx, 5, inertias + i * 0x1Cu);
        setReg(ctx, 6, c);
        call(rdram, ctx, runtime, 0x2A9380u);
        const float mass = ctx->f[0];
        g.stf(masses + i * 4u, mass);
        total = add_s(total, mass);
        if (keepCenter == 0)
        {
            g.stf(center, add_s(g.ldf(center), mul_s(g.ldf(c), mass)));
            g.stf(center + 4u, add_s(g.ldf(center + 4u), mul_s(g.ldf(c + 4u), g.ldf(masses + i * 4u))));
            g.stf(center + 8u, add_s(g.ldf(center + 8u), mul_s(g.ldf(c + 8u), g.ldf(masses + i * 4u))));
        }
    }

    if (le_s(total, fbits(0x00800000u))) // FLT_MIN
    {
        g.stf(inertiaOut, 1.0f);
        g.stf(inertiaOut + 4u, 1.0f);
        g.stf(inertiaOut + 8u, 1.0f);
        g.st32(inertiaOut + 0xCu, 0);
        g.stf(inertiaOut + 0x18u, 1.0f);
        g.st32(inertiaOut + 0x10u, 0);
        g.st32(inertiaOut + 0x14u, 0);
        total = g.ldf(inertiaOut + 0xCu);
    }
    else
    {
        if (keepCenter == 0)
        {
            const float inv = div_s(1.0f, total);
            const float x = g.ldf(center), y = g.ldf(center + 4u), z = g.ldf(center + 8u);
            g.stf(center, mul_s(x, inv));
            g.stf(center + 8u, mul_s(z, inv));
            g.stf(center + 4u, mul_s(y, inv));
        }
        const uint32_t local = sp + 0x30u, world = sp + 0x60u, P = sp + 0x90u, d = sp + 0xC0u;
        // sum[k] += v[k] * s for the six elements +0xC..+0x20 of a matrix v
        const auto addLower = [&](uint32_t v, float s) {
            for (uint32_t k = 3; k < 9; ++k)
                g.stf(sp + k * 4u, add_s(g.ldf(sp + k * 4u), mul_s(g.ldf(v + k * 4u), s)));
        };
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t mass = masses + i * 4u, c = centres + i * 0xCu;
            if (!lt_s(0.0f, g.ldf(mass)))
                continue;
            setReg(ctx, 4, local);
            setReg(ctx, 5, inertias + i * 0x1Cu);
            call(rdram, ctx, runtime, 0x2B3020u);
            setReg(ctx, 4, world);
            setReg(ctx, 5, local);
            setReg(ctx, 6, bodies + i * 0x60u);
            call(rdram, ctx, runtime, 0x2D5790u);
            const float share = div_s(g.ldf(mass), total);
            for (uint32_t k = 0; k < 3; ++k)
                g.stf(sp + k * 4u, add_s(g.ldf(sp + k * 4u), mul_s(g.ldf(world + k * 4u), share)));
            addLower(world, share);
            const float dx = sub_s(g.ldf(c), g.ldf(center));
            g.stf(d, dx);
            const float dy = sub_s(g.ldf(c + 4u), g.ldf(center + 4u));
            g.stf(d + 4u, dy);
            const float dz = sub_s(g.ldf(c + 8u), g.ldf(center + 8u));
            g.stf(d + 8u, dz);
            const float yy = mul_s(neg_s(dy), dy), zz = mul_s(dz, dz);
            const float p0 = sub_s(yy, zz), p1 = mul_s(dx, dy), p2 = mul_s(dx, dz);
            const float p4 = sub_s(mul_s(neg_s(dx), dx), zz), p5 = mul_s(dy, dz), p8 = sub_s(yy, mul_s(dx, dx));
            g.stf(P + 0x14u, p5);
            g.stf(P + 0x18u, p2);
            g.stf(P + 0x20u, p8);
            g.stf(P + 0x10u, p4);
            g.stf(P + 0xCu, p1);
            g.stf(P, p0);
            g.stf(P + 4u, p1);
            g.stf(P + 8u, p2);
            g.stf(P + 0x1Cu, p5);
            const float s = div_s(neg_s(g.ldf(mass)), total);
            const float q1 = mul_s(p1, s);
            g.stf(sp, add_s(g.ldf(sp), mul_s(p0, s)));
            g.stf(sp + 4u, add_s(g.ldf(sp + 4u), q1));
            g.stf(sp + 8u, add_s(g.ldf(sp + 8u), mul_s(p2, s)));
            g.stf(sp + 0xCu, add_s(g.ldf(sp + 0xCu), q1));
            for (uint32_t k = 4; k < 9; ++k)
                g.stf(sp + k * 4u, add_s(g.ldf(sp + k * 4u), mul_s(g.ldf(P + k * 4u), s)));
        }
        setReg(ctx, 4, inertiaOut);
        setReg(ctx, 5, sp);
        call(rdram, ctx, runtime, 0x2B4030u);
    }
    setReg(ctx, 5, 0x730000u); // a1
    setReg(ctx, 4, centres);
    fn(g.ld32(kHooks + 0x10Cu));
    setReg(ctx, 4, masses);
    fn(g.ld32(kHooks + 0x10Cu));
    setReg(ctx, 4, inertias);
    fn(g.ld32(kHooks + 0x10Cu));
    ctx->f[0] = total;
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    ctx->f[20] = g.ldf(sp + 0x190u);
    ctx->f[21] = g.ldf(sp + 0x198u);
    retVoid(ctx);
}
