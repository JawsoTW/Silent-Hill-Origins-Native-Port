// 0x2DF290 Release708068 (...): calls 0x2E0B40(0x708068) (a static object), then clears the word at gp-0x7410; returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2DF290, Release708068, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x708068u});
    g.st32(reg(ctx, 28) - 0x7410, 0);
    ret(ctx, r);
}
