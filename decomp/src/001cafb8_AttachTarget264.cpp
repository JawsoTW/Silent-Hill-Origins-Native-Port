// 0x1CAFB8 AttachTarget264(obj, target): obj+0x264 = target; h = 0x1F48D0(obj, target); if set, h = 0x1F4F58(h,
// word at 0x339950, 0); if set, 0x1F4D20(h, word at target+0x64, obj + 0x268).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CAFB8, AttachTarget264, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), target = arg(ctx, 1);
    g.st32(obj + 0x264u, target);
    const uint32_t kind = g.ld32(target + 0x64u);
    const uint32_t world = g.ld32(0x339950u);
    call(rdram, ctx, runtime, 0x1F48D0u);
    uint64_t h = reg64(ctx, 2);
    setReg64(ctx, 4, h);
    if (h == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, world);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    h = reg64(ctx, 2);
    setReg64(ctx, 4, h);
    if (h == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, kind);
    setReg(ctx, 6, obj + 0x268u);
    call(rdram, ctx, runtime, 0x1F4D20u);
    retVoid(ctx);
}
