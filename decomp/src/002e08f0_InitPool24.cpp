// 0x2E08F0 InitPool24 (): makes the ring at gp-0x6FC0 empty and sets the flag at gp-0x73D4, then p = 0x2E09C0(0x24, 0x10, 0x40, 0,
// t0 = 0x7080B8, t1 = 0x40800) goes to gp-0x73D0; on success takes p's own node (+0x1C / +0x20) out of its list and
// returns 1; else clears the flag and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E08F0, InitPool24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FC0;
    g.st32(head + 4, head);
    g.st32(gp - 0x73D4, 1);
    g.st32(head, head);
    setReg(ctx, 8, 0x7080B8u);
    setReg(ctx, 9, 0x40800u);
    const uint32_t pool = jal(rdram, ctx, runtime, 0x2E09C0u, {0x24u, 0x10u, 0x40u, 0u});
    const uint64_t pool64 = reg64(ctx, 2);
    g.st32(gp - 0x73D0, pool);
    if (pool64 == 0)
    {
        g.st32(gp - 0x73D4, 0);
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(pool + 0x20), g.ld32(pool + 0x1C));
    g.st32(g.ld32(pool + 0x1C) + 4, g.ld32(pool + 0x20));
    ret(ctx, 1);
}
