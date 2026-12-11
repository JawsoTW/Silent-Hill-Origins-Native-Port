// 0x2DB008 FreeAllInRing7028 (): 0x2DB230(node - 0x20) for every node of the ring at gp-0x7028 until it is empty, resets the ring,
// 0x2E0B40(0x707C70), then clears gp-0x749C
#include "decomp_d.h"

PS2X_DECOMP(0x2DB008, FreeAllInRing7028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x7028;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2DB230u, {node - 0x20});
    g.st32(head + 4, head);
    g.st32(head, head);
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x707C70u});
    g.st32(gp - 0x749C, 0);
    retVoid(ctx);
}
