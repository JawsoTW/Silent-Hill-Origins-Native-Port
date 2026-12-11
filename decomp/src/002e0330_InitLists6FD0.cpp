// 0x2E0330 InitLists6FD0 (): sets the word at gp-0x73F8 to 1, makes the rings at gp-0x6FD0 and gp-0x6FD8 empty (both links to
// themselves), then calls 0x2E1DA8(gp-0x6FD0); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E0330, InitLists6FD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t first = gp - 0x6FD0, second = gp - 0x6FD8;
    g.st32(gp - 0x73F8, 1);
    g.st32(gp - 0x6FCC, first);
    g.st32(gp - 0x6FD0, first);
    g.st32(gp - 0x6FD4, second);
    g.st32(gp - 0x6FD8, second);
    jal(rdram, ctx, runtime, 0x2E1DA8u, {first});
    ret(ctx, 1);
}
