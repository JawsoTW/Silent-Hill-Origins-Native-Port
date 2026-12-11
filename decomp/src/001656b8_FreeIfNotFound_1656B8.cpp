// 0x1656B8 FreeIfNotFound_1656B8(unused, x): unless the function at 0x7310B0 finds something
// (fn(x->+0x14, 0x693DD0)), frees x->+0x18->+8 (func_2022E0 (0x2022E0)) when set and clears it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1656B8, FreeIfNotFound_1656B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    if (call(rdram, ctx, runtime, g.ld32(0x7310B0u), {g.ld32(x + 0x14), 0x693DD0u}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t p = g.ld32(x + 0x18);
    if (g.ld32(p + 8) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(p + 8)});
        g.st32(p + 8, 0);
    }
    retVoid(ctx);
}
