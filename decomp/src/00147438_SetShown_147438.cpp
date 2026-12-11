// 0x147438 SetShown_147438(obj, on): with the item i = obj->+0x54: on -> unless i->+0x24 is already set,
// func_199510 (0x199510)(*0x338BC4, obj->+0x58, i, -1, 7) and func_2ACEE0 (0x2ACEE0)(i->+0x24, i, the halfword at
// obj + 0x60); off -> when i->+0x24 is set, func_2ACEE0(it, i, 0) and func_199668 (0x199668)(*0x338BC4, i)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147438, SetShown_147438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        const uint32_t item = g.ld32(obj + 0x54);
        setReg(ctx, 2, g.ld32(item + 0x24));
        if (g.ld32(item + 0x24) != 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x199510u, {g.ld32(0x338BC4u), g.ld32(obj + 0x58), item, 0xFFFFFFFFu, 7});
        const uint32_t i2 = g.ld32(obj + 0x54);
        call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(i2 + 0x24), i2, g.ld16(obj + 0x60)});
        retVoid(ctx);
        return;
    }
    const uint32_t item = g.ld32(obj + 0x54);
    if (g.ld32(item + 0x24) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(item + 0x24), item, 0});
    call(rdram, ctx, runtime, 0x199668u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54)});
    retVoid(ctx);
}
