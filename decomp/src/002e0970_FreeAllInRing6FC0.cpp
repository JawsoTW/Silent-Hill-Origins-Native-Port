// 0x2E0970 FreeAllInRing6FC0 (): frees every node of the ring at gp-0x6FC0 with 0x2E0B40(node - 0x1C) until it is empty, then
// 0x2E0B40(the word at gp-0x73D0) and clears gp-0x73D0 and gp-0x73D4
#include "decomp_d.h"

PS2X_DECOMP(0x2E0970, FreeAllInRing6FC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FC0;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2E0B40u, {node - 0x1C});
    jal(rdram, ctx, runtime, 0x2E0B40u, {g.ld32(gp - 0x73D0)});
    g.st32(gp - 0x73D0, 0);
    g.st32(gp - 0x73D4, 0);
    retVoid(ctx);
}
