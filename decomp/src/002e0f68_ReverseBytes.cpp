// 0x2E0F68 ReverseBytes (buf, n): reverses the n bytes in place (n / 2 swaps); v0 = the last byte taken from the back (left as it
// was when n < 2)
#include "decomp_d.h"

PS2X_DECOMP(0x2E0F68, ReverseBytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t half = n >> 1;
    if (half == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t front = buf, back = n + (buf - 1), last = 0;
    for (uint32_t i = 0; i < half; ++i)
    {
        last = g.ld8(back);
        const uint32_t b = g.ld8(front);
        g.st8(front, static_cast<uint8_t>(last));
        g.st8(back, static_cast<uint8_t>(b));
        ++front;
        --back;
    }
    ret(ctx, last);
}
