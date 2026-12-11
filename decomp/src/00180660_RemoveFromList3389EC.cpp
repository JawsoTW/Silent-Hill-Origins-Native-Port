// 0x180660 RemoveFromList3389EC(item): the same as RemoveFromList3389E8 (0x180538) for the list at the word
// 0x3389EC: the first node holding item is unlinked and freed (func_2022E0 (0x2022E0)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180660, RemoveFromList3389EC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kHead = 0x3389ECu;
    const uint64_t item = reg64(ctx, 4);
    uint64_t v0 = 0x340000u;
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(kHead); node != 0; node = g.ld32(node + 4))
    {
        v0 = sext(g.ld32(node));
        if (v0 == item)
        {
            if (node == g.ld32(kHead))
                g.st32(kHead, g.ld32(node + 4));
            if (prev != 0)
                g.st32(prev + 4, g.ld32(node + 4));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            return retVoid(ctx);
        }
        prev = node;
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
