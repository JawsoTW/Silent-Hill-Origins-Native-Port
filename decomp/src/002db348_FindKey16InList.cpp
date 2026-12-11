// 0x2DB348 FindKey16InList (key): 0 for no key; else the first entry of the ring list at gp-0x7028 (links 0x20 into each entry)
// whose 16-byte key (entry->+0) equals key (0x2DF450), else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DB348, FindKey16InList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), head = reg(ctx, 28) - 0x7028;
    if (key == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
        if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(link - 0x20), key}) == 0)
        {
            ret(ctx, link - 0x20);
            return;
        }
    ret(ctx, 0);
}
