// 0x1A4E80 FindByName48(list, name): list = {count, item pointers...}; the first item whose name (item+0x48) gives
// 0x317258(name of item, name) == 0; 0 if none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4E80, FindByName48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    if (g.ld32(list) == 0)
        return ret(ctx, 0);
    uint32_t s0 = list + 4u;
    for (uint64_t i = 0;;)
    {
        setReg(ctx, 4, g.ld32(g.ld32(s0) + 0x48u));
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x317258u);
        if (reg64(ctx, 2) == 0)
            return ret(ctx, g.ld32(s0));
        ++i;
        if (!(i < sext(g.ld32(list))))
            return ret(ctx, 0);
        s0 += 4u;
    }
}
