// 0x320B48 __d2b (ptr, d, e, bits) (newlib dtoa): the double d (64-bit, sign dropped) as a Bigint (Balloc 0x31FDF0(ptr, 1)) of its
// mantissa with the trailing zero bits shifted out (lo0bits 0x320198); *e = the binary exponent of its lowest bit and
// *bits = the number of significant bits (hi0bits 0x320110 for denormals); returns the Bigint
#include "decomp_d.h"

PS2X_DECOMP(0x320B48, __d2b, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t e = arg(ctx, 2), bits = arg(ctx, 3);
    uint64_t d = reg64(ctx, 5);
    const uint32_t b = jal(rdram, ctx, runtime, 0x31FDF0u, {arg(ctx, 0), 1u});
    const uint32_t hi = static_cast<uint32_t>(static_cast<int64_t>(d) >> 32);
    d = (d & 0xFFFFFFFFull) | (static_cast<uint64_t>(hi & 0x7FFFFFFFu) << 32);
    const uint32_t x = b + 0x14, yAt = frame.at(0), zAt = frame.at(4);
    const uint32_t de = static_cast<uint32_t>(d >> 52);
    g.st32(zAt, hi & 0xFFFFF);
    if (de != 0)
        g.st32(zAt, (hi & 0xFFFFF) | 0x100000);
    const uint32_t y = static_cast<uint32_t>(d);
    g.st32(yAt, y);
    uint32_t k, i;
    if (y != 0)
    {
        k = jal(rdram, ctx, runtime, 0x320198u, {yAt});
        if (k != 0)
        {
            g.st32(b + 0x14, g.ld32(yAt) | (g.ld32(zAt) << ((0u - k) & 31)));
            g.st32(zAt, g.ld32(zAt) >> (k & 31));
        }
        else
            g.st32(b + 0x14, g.ld32(yAt));
        const uint32_t z = g.ld32(zAt);
        i = z != 0 ? 2 : 1;
        g.st32(x + 4, z);
        g.st32(b + 0x10, i);
    }
    else
    {
        k = jal(rdram, ctx, runtime, 0x320198u, {zAt});
        i = 1;
        g.st32(b + 0x10, 1);
        k += 32;
        g.st32(b + 0x14, g.ld32(zAt));
    }
    if (de != 0)
    {
        g.st32(e, de + (k - 0x433));
        g.st32(bits, 0x35 - k);
    }
    else
    {
        g.st32(e, k - 0x432);
        const uint32_t h = jal(rdram, ctx, runtime, 0x320110u, {g.ld32(x + (i << 2) - 4)});
        g.st32(bits, (i << 5) - h);
    }
    ret(ctx, b);
}
