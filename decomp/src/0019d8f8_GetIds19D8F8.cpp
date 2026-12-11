// 0x19D8F8 GetIds19D8F8(obj): obj->+0x18 = (the word at 0x6862A0)->+8; a = 0x1DDB60(obj): obj->+0x1C = 0 or
// (a->+0x10)->+8; b = 0x1EE0D0(a0 as that call left it): obj->+0x20 = 0 (returns 0) or (b->+0x10)->+8 (returns
// b->+0x10)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D8F8, GetIds19D8F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x18, g.ld32(g.ld32(0x6862A0u) + 8));
    const uint32_t a = call(rdram, ctx, runtime, 0x1DDB60u); // obj (a0) as it came
    g.st32(obj + 0x1C, reg64(ctx, 2) == 0 ? 0u : g.ld32(g.ld32(a + 0x10) + 8));
    const uint32_t b = call(rdram, ctx, runtime, 0x1EE0D0u);
    if (reg64(ctx, 2) == 0)
    {
        g.st32(obj + 0x20, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t node = g.ld32(b + 0x10);
    g.st32(obj + 0x20, g.ld32(node + 8));
    ret(ctx, node);
}
