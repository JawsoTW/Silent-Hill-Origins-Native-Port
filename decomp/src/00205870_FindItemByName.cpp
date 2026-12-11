// 0x205870 FindItemByName(list, name): walks the nodes at list+4 (node {+0 item, +4 next}) and returns the first item
// for which the compare function at 0x7310B8 gives 0 for (name, word item+0x1C); 0 when none does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205870, FindItemByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t name = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 4u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t compare = g.ld32(0x7310B8u);
        setReg(ctx, 3, item);
        setReg(ctx, 2, compare);
        if (call(rdram, ctx, runtime, compare, {name, g.ld32(item + 0x1Cu)}) == 0)
        {
            ret(ctx, g.ld32(node));
            return;
        }
    }
    ret(ctx, 0);
}
