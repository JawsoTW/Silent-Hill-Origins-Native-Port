// 0x320258 CreateWithValue (a, value): p = 0x31FDF0(a, 1); p->+0x14 = value, p->+0x10 = 1; returns p
#include "decomp_d.h"

PS2X_DECOMP(0x320258, CreateWithValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x31FDF0u, {arg(ctx, 0), 1u});
    g.st32(p + 0x14, value);
    g.st32(p + 0x10, 1);
    ret(ctx, p);
}
