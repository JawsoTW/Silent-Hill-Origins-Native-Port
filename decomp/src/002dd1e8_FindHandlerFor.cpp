// 0x2DD1E8 FindHandlerFor (obj, key): walks the ring at obj + 0xC (next at +4); for each node's item (+8) whose +4 is set, returns the item
// when 0x2DF480(item->+4, key) returns 0; 0 when none
#include "decomp_d.h"

PS2X_DECOMP(0x2DD1E8, FindHandlerFor, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0) + 0xC, key = arg(ctx, 1);
    for (uint32_t node = g.ld32(head + 4); node != head; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node + 8);
        const uint32_t handler = g.ld32(item + 4);
        if (handler == 0)
            continue;
        jal(rdram, ctx, runtime, 0x2DF480u, {handler, key});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, item);
            return;
        }
    }
    ret(ctx, 0);
}
