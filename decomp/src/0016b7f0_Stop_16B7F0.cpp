// 0x16B7F0 Stop_16B7F0(obj): without +0x84 it clears +0x248 of the object at 0x339168. When running (+0x70): stops the
// sound handle +0x4C ({handle, 0} to NotifyAndRelease 0x1FF460 unless null or empty), clears +0x70, unregisters +0x38
// from 0x6F8880 and 0x6F8898 (ReleaseRef 0x1FEC30), and resets the fader 0x6B4120 (ResetState1C 0x1EFC08): with +0x60
// then Reset_16BC90 (0x16BC90)(obj); with +0x64 twice, with +0x68 = 1, +0x6C = 0, and starts it at the speed
// 1 / +0x78 (func_1EFD78 (0x1EFD78)(fader, 0, 1, 0)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16B7F0, Stop_16B7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0);
    if (g.ld32(obj + 0x84) == 0)
        g.st32(g.ld32(0x339168u) + 0x248, 0);
    if (g.ld32(obj + 0x70) == 0)
        return ret(ctx, 0u);
    const uint32_t handle = g.ld32(obj + 0x4C);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    g.st32(obj + 0x70, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8898u});
    if (g.ld32(obj + 0x60) != 0)
    {
        setReg(ctx, 2, 0x6B0000u);
        call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
        call(rdram, ctx, runtime, 0x16BC90u, {obj});
        return retVoid(ctx);
    }
    if (g.ld32(obj + 0x64) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x68, 1);
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    ctx->f[0] = g.ldf(obj + 0x78);
    ctx->f[12] = div_s(1.0f, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 1, 0});
    retVoid(ctx);
}
