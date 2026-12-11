// 0x13D660 AnyAccepts_13D660(a, b): 1 when func_13D210 (0x13D210)(node, a, b) returns nonzero for a node of
// the list at *0x338420 (next at +0x18C) with +0x180, +0xE8 and +0x178 set and +0x140 0; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D660, AnyAccepts_13D660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    for (uint32_t node = g.ld32(0x338420u); node != 0; node = g.ld32(node + 0x18C))
    {
        if (g.ld32(node + 0x180) == 0 || g.ld32(node + 0xE8) == 0 || g.ld32(node + 0x178) == 0 ||
            g.ld32(node + 0x140) != 0)
            continue;
        if (call(rdram, ctx, runtime, 0x13D210u, {node, a, b}) != 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
