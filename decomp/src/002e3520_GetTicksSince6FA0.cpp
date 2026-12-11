// 0x2E3520 GetTicksSince6FA0 (): now = 0x2E3568 (the COP0 count); returns now - the start word at gp-0x6FA0, one less when now is
// below the start (as the game does it)
#include "decomp_d.h"

PS2X_DECOMP(0x2E3520, GetTicksSince6FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t now = jal(rdram, ctx, runtime, 0x2E3568u);
    const uint32_t begin = g.ld32(reg(ctx, 28) - 0x6FA0);
    if (now < begin)
        now -= 1;
    ret(ctx, now - begin);
}
