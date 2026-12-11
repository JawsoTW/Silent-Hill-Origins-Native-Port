// 0x2E1650 InitPool1C (): makes the ring at gp-0x6FB8 empty, then r = 0x2E09C0(0x1C, 8, 0x40, 0, t0 = 0x708108, t1 = 0x40800) (a
// pool); on success sets the flag at gp-0x73C8 and returns 1, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E1650, InitPool1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FB8;
    g.st32(head + 4, head);
    g.st32(head, head);
    setReg(ctx, 8, 0x708108u);
    setReg(ctx, 9, 0x40800u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x1Cu, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(gp - 0x73C8, 1);
    ret(ctx, 1);
}
