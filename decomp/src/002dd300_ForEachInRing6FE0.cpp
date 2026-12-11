// 0x2DD300 ForEachInRing6FE0 (x): 0x2E0D08(node - 0x10, x) for every node of the ring at gp-0x6FE0 (the next link read after each
// call)
#include "decomp_d.h"

PS2X_DECOMP(0x2DD300, ForEachInRing6FE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    const uint32_t head = reg(ctx, 28) - 0x6FE0;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(node))
        jal(rdram, ctx, runtime, 0x2E0D08u, {node - 0x10, x});
    retVoid(ctx);
}
