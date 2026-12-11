// 0x177B88 Close_177B88(obj): when open (+0xA0 bit 0): tells the handle 0x6BF888 ({handle, obj} to NotifyAndRelease
// 0x1FF460 unless null or empty), calls func_2043B0 (0x2043B0) and func_177CA0 (0x177CA0)(obj), tells 0x6BF8A0 the
// same way, drops its child (ReplaceChild_178BA0 (0x178BA0)(obj, 0, 0, 0, 0)), clears bit 0, calls DoNothing_199440
// (0x199440)(the word 0x338BC4), tells 0x6BEFF0 ({handle, 0}) and resets the scales (ResetScales339CCC 0x1D7560).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x177B88, Close_177B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0);
    if ((g.ld32(obj + 0xA0) & 1) == 0)
        return ret(ctx, 0u);
    // {handle, value} to NotifyAndRelease unless the handle is the null one or empty
    const auto notify = [&](uint32_t handle, uint32_t value) {
        if (handle == g.ld32(0x701A70u) || g.ld32(handle) == 0)
            return false;
        g.st32(pair, handle);
        g.st32(pair + 4, value);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return true;
    };
    notify(g.ld32(0x6BF888u), obj);
    call(rdram, ctx, runtime, 0x2043B0u);
    call(rdram, ctx, runtime, 0x177CA0u, {obj});
    setReg(ctx, 5, 0);
    notify(g.ld32(0x6BF8A0u), obj);
    call(rdram, ctx, runtime, 0x178BA0u, {obj, 0, 0, 0, 0});
    g.st32(obj + 0xA0, g.ld32(obj + 0xA0) & ~1u);
    call(rdram, ctx, runtime, 0x199440u, {g.ld32(0x338BC4u)});
    notify(g.ld32(0x6BEFF0u), 0);
    call(rdram, ctx, runtime, 0x1D7560u);
    retVoid(ctx);
}
