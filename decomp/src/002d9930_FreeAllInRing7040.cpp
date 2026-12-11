// 0x2D9930 FreeAllInRing7040 (): 0x2D9AD0(node - 8, 0) for every node of the ring at gp-0x7040 until it is empty, then
// 0x2E0B40(0x707BF8) and clears gp-0x74B0
#include "decomp_d.h"

PS2X_DECOMP(0x2D9930, FreeAllInRing7040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x7040;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2D9AD0u, {node - 8, 0u});
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x707BF8u});
    g.st32(gp - 0x74B0, 0);
    retVoid(ctx);
}
