// 0x2DA8A0 ForEachInList (fn, user): walks the ring headed at gp-0x7038 (links at +0 of each item's +4 field) and calls
// fn(item, user) for each; stops and returns 0 as soon as one returns 0. Otherwise v0 is the last call's result, or
// v0 as it came in for an empty ring
#include "decomp_d.h"

PS2X_DECOMP(0x2DA8A0, ForEachInList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = arg(ctx, 0), user = arg(ctx, 1);
    const uint32_t head = reg(ctx, 28) - 0x7038;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        if (jal(rdram, ctx, runtime, fn, {link - 4, user}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    retVoid(ctx);
}
