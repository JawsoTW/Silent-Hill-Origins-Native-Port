// 0x137818 CheckLook_137818(obj): with a target +0x1B80: the facing func_13C3C0 (0x13C3C0)(obj) dotted with
// +0x1A40..+0x1A48 is compared with the cached cosine *0x6B4690 (func_26C3A0 (0x26C3A0)(5 degrees) the first time,
// marked
// by *0x6B4694); when it is at least that, func_189328 (0x189328)(target, obj), +0x1B80 = 0, +0x1860 = +0x1864 = 1
// unless
// +0x1874 was set, and +0x1874 = 1. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137818, CheckLook_137818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t dir = frame.at(0);
    if (g.ld32(obj + 0x1B80) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(dir + i, g.ld32(facing + i));
    const uint32_t want = obj + 0x1A40;
    ctx->f[0] = g.ldf(want);
    ctx->f[3] = g.ldf(want + 4);
    ctx->f[1] = FPU_MUL_S(g.ldf(dir), ctx->f[0]);
    ctx->f[2] = FPU_MUL_S(g.ldf(dir + 4), ctx->f[3]);
    ctx->f[4] = g.ldf(want + 8);
    ctx->f[0] = FPU_MUL_S(g.ldf(dir + 8), ctx->f[4]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    const float dot = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    if (g.ld32(0x6B4694u) == 0)
    {
        ctx->f[12] = asFloat(0x3DB2B8C2u); // 5 degrees in radians
        call(rdram, ctx, runtime, 0x26C3A0u);
        g.stf(0x6B4690u, ctx->f[0]);
        g.st32(0x6B4694u, 1);
    }
    ctx->f[0] = g.ldf(0x6B4690u);
    if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], dot)))
    {
        ret(ctx, g.ld32(0x6B4694u));
        return;
    }
    call(rdram, ctx, runtime, 0x189328u, {g.ld32(obj + 0x1B80), obj});
    const uint32_t was = g.ld32(obj + 0x1874);
    g.st32(obj + 0x1B80, 0);
    if (was == 0)
    {
        g.st32(obj + 0x1864, 1);
        g.st32(obj + 0x1860, 1);
    }
    g.st32(obj + 0x1874, 1);
    ret(ctx, was);
}
