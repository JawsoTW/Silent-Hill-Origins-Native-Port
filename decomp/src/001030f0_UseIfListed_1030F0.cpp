// 0x1030F0 UseIfListed_1030F0(obj, key): when key is in the list at the word 0x338280 ->+8 (node +0 key, +4
// next) and is not 0, func_103880 (0x103880)(key, obj); else returns the node found (or 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1030F0, UseIfListed_1030F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t node = g.ld32(g.ld32(0x338280u) + 8); node != 0; node = g.ld32(node + 4))
    {
        if (sext(g.ld32(node)) == key)
        {
            found = node;
            break;
        }
    }
    setReg(ctx, 2, found);
    if (found != 0 && key != 0)
    {
        setReg64(ctx, 4, key);
        setReg64(ctx, 5, obj);
        call(rdram, ctx, runtime, 0x103880u);
    }
    retVoid(ctx);
}
