// 0x188B68 RemoveAt188BD8(obj, x): i = 0x188BD8(obj, x): i < 0 (all 64 bits, signed): returns i; else
// the last word of the array at obj (count at obj->+0x100) moves to slot i, the last slot = 0, the count goes down
// by one; returns the last slot
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188B68, RemoveAt188BD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x188BD8u); // obj and x as they came
    const uint64_t i = reg64(ctx, 2);
    if (static_cast<int64_t>(i) < 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t last = g.ld32(obj + 0x100) - 1;
    if (sext(last) != i)
        g.st32(obj + (static_cast<uint32_t>(i) << 2), g.ld32(obj + (last << 2)));
    const uint32_t slot = obj + (last << 2);
    g.st32(slot, 0);
    g.st32(obj + 0x100, g.ld32(obj + 0x100) - 1);
    ret(ctx, slot);
}
