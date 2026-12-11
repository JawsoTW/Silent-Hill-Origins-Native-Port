// 0x14DEE8 SetLookBasis(obj, dir): obj->+0x170 = obj->+0x7C (12 bytes); forward obj->+0x160 = -dir, made
// unit length (Vec3Normalize (0x24EA20)); up obj->+0x150 = (0, 1, 0), or (0, 0, 1) when |forward.y| is 0.7 or more;
// right obj->+0x140 = up x forward, normalised, then up = forward x right, normalised; returns what the last
// Vec3Normalize returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x14DEE8, SetLookBasis, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const uint64_t pos = g.ldu64(obj + 0x7C);
    const uint32_t posZ = g.ld32(obj + 0x84);
    g.stu64(obj + 0x170, pos);
    g.st32(obj + 0x178, posZ);
    for (uint32_t k = 0; k < 12; k += 4)
        g.stf(obj + 0x160 + k, FPU_NEG_S(g.ldf(dir + k)));
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x160, obj + 0x160});
    const float fy = FPU_ABS_S(g.ldf(obj + 0x164));
    g.st32(obj + 0x150, 0);
    if (setCC(ctx, FPU_C_LT_S(fy, asFloat(0x3F333333u))))
    {
        g.stf(obj + 0x154, 1.0f);
        g.st32(obj + 0x158, 0);
    }
    else
    {
        g.stf(obj + 0x158, 1.0f);
        g.st32(obj + 0x154, 0);
    }
    // out = a x b for the vectors at obj + a and obj + b, stored x, z, y as the game does
    auto cross = [&](uint32_t out, uint32_t a, uint32_t b) {
        const float ax = g.ldf(obj + a), ay = g.ldf(obj + a + 4), az = g.ldf(obj + a + 8);
        const float bx = g.ldf(obj + b), by = g.ldf(obj + b + 4), bz = g.ldf(obj + b + 8);
        const float x = FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by));
        const float z = FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx));
        const float y = FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz));
        g.stf(obj + out, x);
        g.stf(obj + out + 8, z);
        g.stf(obj + out + 4, y);
    };
    cross(0x140, 0x150, 0x160);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x140, obj + 0x140});
    cross(0x150, 0x160, 0x140);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x150, obj + 0x150});
    retVoid(ctx);
}
