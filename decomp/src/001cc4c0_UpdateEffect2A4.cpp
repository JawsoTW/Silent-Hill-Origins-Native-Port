// 0x1CC4C0 UpdateEffect2A4(obj, info): while obj+0x2A4 is set, adds the frame time (info+4) to the timer at +0x2A8 and
// at 1.5 or more calls 0x1AFB78(+0x44, 1, 1) and clears +0x2A4; then 0x1CC640, 0x1CC5A8, 0x1CB670 (obj, time) and
// 0x1CB7C0(obj); +0x26C = 1 only when +0x2DC, +0x2F8, +0x314, +0x330, +0x34C and +0x270 are all 0 (else 0). 0x30-byte
// frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CC4C0, UpdateEffect2A4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), info64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), info = static_cast<uint32_t>(info64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, info64);
    const uint32_t on = g.ld32(obj + 0x2A4u);
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const float dt = g.ldf(info + 4u);
        const float t = add_s(g.ldf(obj + 0x2A8u), dt);
        ctx->f[0] = t;
        ctx->f[1] = dt;
        ctx->f[2] = 1.5f;
        setReg(ctx, 1, 0x3FC00000u);
        g.stf(obj + 0x2A8u, t);
        if (le_s(1.5f, t))
        {
            call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
            g.st32(obj + 0x2A4u, 0);
        }
    }
    for (const uint32_t fn : {0x1CC640u, 0x1CC5A8u, 0x1CB670u})
    {
        ctx->f[12] = g.ldf(info + 4u);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, fn);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x1CB7C0u);
    uint32_t idle = 1;
    for (const uint32_t off : {0x2DCu, 0x2F8u, 0x314u, 0x330u, 0x34Cu, 0x270u})
    {
        const uint32_t v = g.ld32(obj + off);
        setReg(ctx, 2, v);
        if (v != 0)
        {
            idle = 0;
            break;
        }
    }
    if (idle)
        setReg(ctx, 2, 1);
    g.st32(obj + 0x26Cu, idle);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
