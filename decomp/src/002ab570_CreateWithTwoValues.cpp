// 0x2AB570 CreateWithTwoValues (a, b): p = 0x2B4AD0(0x60, 0x10, 0x30900) (new), then 0x2AB5D0(p, a, b); returns p
#include "decomp_d.h"

PS2X_DECOMP(0x2AB570, CreateWithTwoValues, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2B4AD0u, {0x60u, 0x10u, 0x30900u});
    jal(rdram, ctx, runtime, 0x2AB5D0u, {p, a, b});
    ret(ctx, p);
}
