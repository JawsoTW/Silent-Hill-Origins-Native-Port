// 0x113DB8 CopyPartIfOverC8(obj): 0x1D7550(obj); when that is non-zero (all 64 bits), 0 < obj->+0xBC and
// obj->+0xC8 < obj->+0xBC (floats): copies the 12 bytes at obj + 0xCC to GetPart40 (0x13C330)(word obj->+8 of
// the table at obj + 0xD8) and returns that; else returns the first call's result (f0 = 0.0 or obj->+0xC8, as the
// compares leave it)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x113DB8, CopyPartIfOverC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1D7550u); // obj (a0) as it came
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float level = g.ldf(obj + 0xBC);
    if (!setCC(ctx, FPU_C_LT_S(0.0f, level)))
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    const float limit = g.ldf(obj + 0xC8);
    if (!setCC(ctx, FPU_C_LT_S(limit, level)))
    {
        ctx->f[0] = limit;
        retVoid(ctx);
        return;
    }
    const uint32_t dst = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + (g.ld32(obj + 8) << 2) + 0xD8)});
    const uint64_t v = g.ldu64(obj + 0xCC);
    const uint32_t w = g.ld32(obj + 0xD4);
    g.stu64(dst, v);
    g.st32(dst + 8, w);
    retVoid(ctx);
}
