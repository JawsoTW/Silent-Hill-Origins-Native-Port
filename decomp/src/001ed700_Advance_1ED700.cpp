// 0x1ED700 Advance_1ED700(set, f12 = dt, f13 = dt2): each step outside 0..10 becomes 0.02; for each of the set's
// entries (count +4, 8-byte entries at *(+8) with the node at +4) the node's time +0x12C grows by dt, then its own
// object (+0) gets 0x1EC6F8(obj, &steps) and the children +0x14 and +0x10 get 0x1ED478(child, &steps).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1ED700, Advance_1ED700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q[0]); // the prologue's saves, which the callees see next to the steps
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), q[6]);
        g.st64(f.at(0x28u), q[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const float kBad = asFloat(0x3CA3D70Au);
    float dt = ctx->f[12], dt2 = ctx->f[13];
    if (FPU_C_OLT_S(dt, 0.0f) || FPU_C_OLT_S(10.0f, dt))
        dt = kBad;
    ctx->f[0] = 0.0f;
    if (FPU_C_OLT_S(dt2, 0.0f))
        dt2 = kBad;
    else
    {
        ctx->f[0] = 10.0f;
        if (FPU_C_OLT_S(10.0f, dt2))
            dt2 = kBad;
    }
    ctx->f[12] = dt;
    ctx->f[13] = dt2;
    const uint32_t steps = f.at(0);
    g.stf(steps + 4u, dt2);
    g.stf(steps, dt);
    uint32_t entry = g.ld32(set + 8u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set + 4u)); ++i, entry += 8u)
    {
        const uint32_t node = g.ld32(entry + 4u);
        const float time = FPU_ADD_S(g.ldf(node + 0x12Cu), g.ldf(steps));
        ctx->f[0] = time;
        const uint32_t own = g.ld32(node);
        g.stf(node + 0x12Cu, time);
        if (own != 0)
            call(rdram, ctx, runtime, 0x1EC6F8u, {own, steps});
        if (g.ld32(node + 0x14u) != 0)
            call(rdram, ctx, runtime, 0x1ED478u, {g.ld32(node + 0x14u), steps});
        if (g.ld32(node + 0x10u) != 0)
            call(rdram, ctx, runtime, 0x1ED478u, {g.ld32(node + 0x10u), steps});
    }
    ret(ctx, 0);
}
