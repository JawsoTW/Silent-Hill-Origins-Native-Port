// 0x2AE030 CreateAndInit2AD9C8 (a, b, c): p = 0x2AD508(a, b, c); when it worked, 0x2AD9C8(p, a, b, c); returns p
#include "decomp_d.h"

PS2X_DECOMP(0x2AE030, CreateAndInit2AD9C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2AD508u);
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 != 0)
        jal(rdram, ctx, runtime, 0x2AD9C8u, {p, a, b, c});
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
