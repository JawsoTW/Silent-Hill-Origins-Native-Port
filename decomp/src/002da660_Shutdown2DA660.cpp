// 0x2DA660 Shutdown2DA660 (): sets gp-0x7030 to 1, calls 0x2DA708(gp-0x74AC word, 0, 0), clears gp-0x74AC, calls 0x2E0B40(0x707C48),
// clears gp-0x74A8; returns the last call's v0
#include "decomp_d.h"

PS2X_DECOMP(0x2DA660, Shutdown2DA660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t current = g.ld32(gp - 0x74AC);
    g.st32(gp - 0x7030, 1);
    jal(rdram, ctx, runtime, 0x2DA708u, {current, 0u, 0u});
    g.st32(gp - 0x74AC, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x707C48u});
    g.st32(gp - 0x74A8, 0);
    ret(ctx, r);
}
