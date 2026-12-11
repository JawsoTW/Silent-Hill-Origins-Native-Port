// 0x2DC5D0 Call2DAA58Then2DA9C0 (...): r = 0x2DAA58 (same arguments); returns 0x2DA9C0(r, 0), then bumps the counter at gp-0x7440 and
// clears the word at gp-0x743C
#include "decomp_d.h"

PS2X_DECOMP(0x2DC5D0, Call2DAA58Then2DA9C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2DAA58u);
    const uint32_t result = jal(rdram, ctx, runtime, 0x2DA9C0u, {r, 0u});
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = g.ld32(gp - 0x7440) + 1;
    g.st32(gp - 0x743C, 0);
    g.st32(gp - 0x7440, count);
    ret(ctx, result);
}
