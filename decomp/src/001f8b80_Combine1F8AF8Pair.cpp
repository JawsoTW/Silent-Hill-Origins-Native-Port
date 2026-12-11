// 0x1F8B80 Combine1F8AF8Pair(a, b, c): x = 0x1F8AF8(a, b, 0), y = 0x1F8AF8(a, c, 0), then returns
// 0x1D7F70(y, x, mode) with mode 16 for a below 31, 8 for a above 63, else 4 (a compared as a signed 64-bit value).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8B80, Combine1F8AF8Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), c = reg64(ctx, 6);
    call(rdram, ctx, runtime, 0x1F8AF8u, {arg(ctx, 0), arg(ctx, 1), 0u});
    const uint64_t x = reg64(ctx, 2);
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, c);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F8AF8u);
    const int64_t sa = static_cast<int64_t>(a);
    const uint32_t mode = sa < 0x1F ? 16u : (sa > 0x3F ? 8u : 4u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, x);
    setReg(ctx, 6, mode);
    call(rdram, ctx, runtime, 0x1D7F70u);
    retVoid(ctx);
}
