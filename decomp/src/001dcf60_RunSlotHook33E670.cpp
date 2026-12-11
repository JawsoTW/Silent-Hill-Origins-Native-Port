// 0x1DCF60 RunSlotHook33E670(obj): for a non-null obj (whole register): the function at 0x33E670 is called with obj,
// then the word at obj + (offset at 0x33E664) + 0x1C = 1. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCF60, RunSlotHook33E670, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    if (obj64 == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    const uint32_t s = static_cast<uint32_t>(obj64) + g.ld32(0x33E664u);
    setReg(ctx, 2, g.ld32(s + 0x18u));
    setReg(ctx, 3, 0x340000u);
    const uint32_t fn = g.ld32(0x33E670u);
    setReg(ctx, 2, fn);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, fn);
    g.st32(s + 0x1Cu, 1);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
