// 0x2E83A8 Decode2E83A8 (a, n, c, k): k as a signed byte; q = (n >> 1) / k (signed; by 0: the game's break 7); k == 1:
// returns 0x2E8790(a, c, q); k == 2: 0x2E88C0(a, c, q); else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E83A8, Decode2E83A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), n = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t k = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 3))));
    const uint32_t q = divLo(ctx, static_cast<uint32_t>(static_cast<int32_t>(n) >> 1), k);
    if (k == 0)
        divZeroBreak(rdram, ctx, runtime);
    uint32_t r = 0;
    if (k == 1)
        r = jal(rdram, ctx, runtime, 0x2E8790u, {a, c, q});
    else if (k == 2)
        r = jal(rdram, ctx, runtime, 0x2E88C0u, {a, c, q});
    ret(ctx, r);
}
