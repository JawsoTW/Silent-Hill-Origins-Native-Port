// 0x2DCEF8 ShutdownRing6FE0 (): with the busy flag at gp-0x7424 set, 0x2DD010(node - 0x1C) for every node of the ring at gp-0x6FE0 until
// it is empty, 0x2E0B40(0x708018), resets the ring and clears the words at gp-0x7420, -0x741C, -0x7428 and -0x7424
#include "decomp_d.h"

PS2X_DECOMP(0x2DCEF8, ShutdownRing6FE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FE0;
    g.st32(gp - 0x7424, 1);
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2DD010u, {node - 0x1C});
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x708018u});
    g.st32(head + 4, head);
    g.st32(head, head);
    for (uint32_t off : {0x7420u, 0x741Cu, 0x7428u, 0x7424u})
        g.st32(gp - off, 0);
    retVoid(ctx);
}
