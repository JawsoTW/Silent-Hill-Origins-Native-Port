// 0x308368 NewHeader40 (x): p = 0x3042B0(x, 0x40); when it worked clears its first 10 words and sets +0x30 = +0x34 = 0x114,
// +0x38 = 4, +0x3C = 0, returning 1; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x308368, NewHeader40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = jal(rdram, ctx, runtime, 0x3042B0u, {arg(ctx, 0), 0x40u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < 10; ++i)
        g.st32(p + 4 * i, 0);
    g.st32(p + 0x30, 0x114);
    g.st32(p + 0x38, 4);
    g.st32(p + 0x3C, 0);
    g.st32(p + 0x34, 0x114);
    ret(ctx, 1);
}
