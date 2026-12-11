// 0x2A05C0 DoubleToBigint (ptr, d (a1, 64 bits), e*, bits*): newlib's d2b: a Bigint (0x29F9D0 Balloc (ptr, 1)) holding d's mantissa
// without its trailing zero bits (0x29FCD8 lo0bits), *e the binary exponent and *bits the significant bits (0x29FC50 hi0bits for
// denormals). Returns the Bigint
#include "decomp_d.h"

PS2X_DECOMP(0x2A05C0, DoubleToBigint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint64_t d = reg64(ctx, 5);
    const uint32_t e = arg(ctx, 2), bitsOut = arg(ctx, 3);
    const uint32_t hi = static_cast<uint32_t>(d >> 32), lo = static_cast<uint32_t>(d);
    const uint32_t b = jal(rdram, ctx, runtime, 0x29F9D0u, {arg(ctx, 0), 1}); // Balloc
    const uint32_t x = b + 0x14;
    const uint32_t z = hi & 0xFFFFF, de = (hi >> 20) & 0x7FF;
    g.st32(sp + 4, de != 0 ? z | 0x100000 : z); // the hidden bit
    g.st32(sp, lo);
    uint32_t k, words;
    if (lo != 0)
    {
        k = jal(rdram, ctx, runtime, 0x29FCD8u, {sp}); // lo0bits (y)
        if (k != 0)
        {
            g.st32(x, g.ld32(sp) | (g.ld32(sp + 4) << ((0u - k) & 31)));
            g.st32(sp + 4, g.ld32(sp + 4) >> (k & 31));
        }
        else
            g.st32(x, g.ld32(sp));
        const uint32_t high = g.ld32(sp + 4);
        words = high != 0 ? 2 : 1;
        g.st32(x + 4, high);
        g.st32(b + 0x10, words);
    }
    else
    {
        k = jal(rdram, ctx, runtime, 0x29FCD8u, {sp | 4}) + 32; // lo0bits (z)
        words = 1;
        g.st32(b + 0x10, 1);
        g.st32(x, g.ld32(sp + 4));
    }
    if (de != 0)
    {
        g.st32(e, de + k - 0x433);
        g.st32(bitsOut, 0x35 - k);
    }
    else
    {
        g.st32(e, k - 0x432);
        g.st32(bitsOut, (words << 5) - jal(rdram, ctx, runtime, 0x29FC50u, {g.ld32(x + words * 4 - 4)})); // hi0bits
    }
    ret(ctx, b);
}
