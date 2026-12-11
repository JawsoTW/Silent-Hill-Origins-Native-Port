// 0x320498 pow5mult (ptr, b, k) (newlib dtoa): b * 5^k: first by 5, 25 or 125 for k & 3 (multadd 0x31FED0 with the table at 0x6B2398), then by
// the cached powers 5^4, 5^8 .. (ptr->+0x48 list, made on demand: i2b 0x320258(ptr, 625), mult 0x320290), freeing the old
// b each time (Bfree 0x31FE98); returns the new b
#include "decomp_d.h"

PS2X_DECOMP(0x320498, pow5mult, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t ptr = arg(ctx, 0);
    int32_t k = static_cast<int32_t>(arg(ctx, 2));
    uint32_t b = arg(ctx, 1);
    if (k & 3)
        b = jal(rdram, ctx, runtime, 0x31FED0u, {ptr, b, g.ld32(0x6B2398u + ((k & 3) - 1) * 4), 0u});
    k >>= 2;
    if (k == 0)
    {
        ret(ctx, b);
        return;
    }
    uint32_t p5 = g.ld32(ptr + 0x48);
    if (p5 == 0)
    {
        p5 = jal(rdram, ctx, runtime, 0x320258u, {ptr, 625u});
        g.st32(ptr + 0x48, p5);
        g.st32(p5, 0);
    }
    for (;;)
    {
        if (k & 1)
        {
            const uint32_t b1 = jal(rdram, ctx, runtime, 0x320290u, {ptr, b, p5});
            jal(rdram, ctx, runtime, 0x31FE98u, {ptr, b});
            b = b1;
        }
        k >>= 1;
        if (k == 0)
            break;
        uint32_t next = g.ld32(p5);
        if (next == 0)
        {
            next = jal(rdram, ctx, runtime, 0x320290u, {ptr, p5, p5});
            g.st32(p5, next);
            g.st32(next, 0);
        }
        p5 = next;
    }
    ret(ctx, b);
}
