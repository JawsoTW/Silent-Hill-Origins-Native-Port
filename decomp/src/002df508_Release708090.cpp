// 0x2DF508 Release708090 (...): calls 0x2E0B40(0x708090) (a static object), then clears the word at gp-0x7408; returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2DF508, Release708090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x708090u});
    g.st32(reg(ctx, 28) - 0x7408, 0);
    ret(ctx, r);
}
