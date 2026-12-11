// 0x146880 UpdateAll_146880(x): for the node list at *0x33847C (next at +0xEC): func_146A70 (0x146A70)(node)
// on each when *0x3384B4 is set, then func_145418 (0x145418)(node, x) on each, then func_1459D0 (0x1459D0)(node, x)
// on
// each
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146880, UpdateAll_146880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(0x3384B4u) != 0)
        for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
            call(rdram, ctx, runtime, 0x146A70u, {node});
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
        call(rdram, ctx, runtime, 0x145418u, {node, x});
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
        call(rdram, ctx, runtime, 0x1459D0u, {node, x});
    retVoid(ctx);
}
