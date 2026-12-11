// 0x137318 UpdateLevel_137318(obj): when bit 19 of the word at obj + 0xB5C is set: with f = func_102530
// (0x102530)(): func_1A0340 (0x1A0340)(obj + 0x320) when f is below the float at +0x1A74, which becomes f, then
// func_1A0368 (0x1A0368)(obj + 0x320, obj->+0x1A70, obj) with f.
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137318, UpdateLevel_137318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t m = obj + 0x320;
    setReg(ctx, 2, (g.ld32(m + 0x83C) >> 19) & 1);
    if (((g.ld32(m + 0x83C) >> 19) & 1) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x102530u);
    const float f = ctx->f[0];
    const float old = g.ldf(obj + 0x1A74);
    ctx->f[0] = old;
    if (FPU_C_LT_S(f, old))
        call(rdram, ctx, runtime, 0x1A0340u, {m});
    g.stf(obj + 0x1A74, f);
    ctx->f[12] = f;
    call(rdram, ctx, runtime, 0x1A0368u, {m, g.ld32(obj + 0x1A70), obj});
    retVoid(ctx);
}
