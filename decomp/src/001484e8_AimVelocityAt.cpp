// 0x1484E8 AimVelocityAt(obj, src, target): speed = obj->+0x138, or with a src (all 64 bits) and
// obj->+0x134 set: src->+0x58 (src->+0x5C when obj->+0x13C is set), back to obj->+0x138 when that is 0 or less;
// obj->+0x148 = GetPart40 (0x13C330)(target) - GetPart40(obj) (called again for each of x, y, z), and unless that is
// 0 it is made unit length (Vec3Normalize (0x24EA20)) and scaled by the speed; returns what the last call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1484E8, AimVelocityAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4), targetWhole = reg64(ctx, 6);
    float speed;
    if (reg64(ctx, 5) == 0 || g.ld32(obj + 0x134) == 0)
        speed = g.ldf(obj + 0x138);
    else
    {
        const uint32_t src = arg(ctx, 1);
        speed = g.ld32(obj + 0x13C) == 0 ? g.ldf(src + 0x58) : g.ldf(src + 0x5C);
        if (setCC(ctx, FPU_C_LE_S(speed, 0.0f)))
            speed = g.ldf(obj + 0x138);
    }
    float d = 0.0f;
    for (uint32_t k = 0; k < 12; k += 4)
    {
        setReg64(ctx, 4, targetWhole);
        const uint32_t to = call(rdram, ctx, runtime, 0x13C330u);
        setReg64(ctx, 4, objWhole);
        const uint32_t from = call(rdram, ctx, runtime, 0x13C330u);
        d = FPU_SUB_S(g.ldf(to + k), g.ldf(from + k));
        g.stf(obj + 0x148 + k, d);
    }
    const float x = g.ldf(obj + 0x148), y = g.ldf(obj + 0x14C);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(d, d));
    if (setCC(ctx, FPU_C_EQ_S(len2, 0.0f)))
    {
        ctx->f[0] = len2;
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x148, obj + 0x148});
    const float nx = FPU_MUL_S(g.ldf(obj + 0x148), speed);
    const float ny = FPU_MUL_S(g.ldf(obj + 0x14C), speed);
    const float nz = FPU_MUL_S(g.ldf(obj + 0x150), speed);
    g.stf(obj + 0x148, nx);
    g.stf(obj + 0x14C, ny);
    g.stf(obj + 0x150, nz);
    ctx->f[0] = nz;
    retVoid(ctx);
}
