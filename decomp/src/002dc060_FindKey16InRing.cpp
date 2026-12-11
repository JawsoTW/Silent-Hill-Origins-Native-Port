// 0x2DC060 FindKey16InRing (list, key): walks the ring list->+4 (links 0x20 into each entry, back to list + 4) for the first
// entry whose 16-byte key (entry->+0) equals key (0x2DF450), else 0. As in the game the first link is tried before the
// end test, so an empty ring compares the list head itself
#include "decomp_d.h"

PS2X_DECOMP(0x2DC060, FindKey16InRing, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), key = arg(ctx, 1), head = list + 4;
    uint32_t link = g.ld32(list + 4);
    for (;;)
    {
        if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(link - 0x20), key}) == 0)
        {
            ret(ctx, link - 0x20);
            return;
        }
        link = g.ld32(link);
        if (link == head)
            break;
    }
    ret(ctx, 0);
}
