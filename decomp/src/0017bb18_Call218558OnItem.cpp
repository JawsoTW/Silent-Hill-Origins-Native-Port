// 0x17BB18 Call218558OnItem(a, b, c, d): 0 when a is 0 (all 64 bits) or r = 0x178E58(the arguments as they
// came) is 0; else 1 when 0x218558(r, b, c, d) is non-zero (all 64 bits), else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BB18, Call218558OnItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x178E58u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x218558u, {r, b, c, d});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
