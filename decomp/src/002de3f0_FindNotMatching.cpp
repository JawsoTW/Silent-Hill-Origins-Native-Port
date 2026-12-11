// 0x2DE3F0 FindNotMatching (unused, owner, &query): walks the ring at owner + 0x20 (entries 0x40 before each link) for the first entry
// where 0x2DF450(entry->+0, query->+0) returns 0; stores it in query->+4 and returns 1, or 0 when none
#include "decomp_d.h"

PS2X_DECOMP(0x2DE3F0, FindNotMatching, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 1) + 0x20, query = arg(ctx, 2);
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(node))
    {
        const uint32_t entry = node - 0x40;
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(entry), g.ld32(query)});
        if (reg64(ctx, 2) == 0)
        {
            g.st32(query + 4, entry);
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
