// 0x2E16B0 FreeAllInRing6FB8 (): 0x2E1268(node - 0x14) for every node of the ring at gp-0x6FB8 until it is empty, then
// 0x2E0B40(0x708108) and clears gp-0x73C8
#include "decomp_d.h"

PS2X_DECOMP(0x2E16B0, FreeAllInRing6FB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FB8;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2E1268u, {node - 0x14});
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x708108u});
    g.st32(gp - 0x73C8, 0);
    retVoid(ctx);
}
