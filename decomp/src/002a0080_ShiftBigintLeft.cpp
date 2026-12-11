// 0x2A0080 ShiftBigintLeft (b, k): newlib's lshift, in place: b shifted left by k bits. Asks 0x29F9D0 (b, size class) for room (the size class
// +4 grows while +8 max words is below the words needed) and shifts its words (+0x10 count, +0x14 words) up by k/32 words and
// k%32 bits, from the top down, zeroing the words below; returns the Bigint (b itself when k is 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2A0080, ShiftBigintLeft, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0), k = arg(ctx, 1);
    if (k == 0)
    {
        ret(ctx, b);
        return;
    }
    const int32_t n = static_cast<int32_t>(k) >> 5;
    const uint32_t words = g.ld32(b + 0x10);
    int32_t k1 = n + static_cast<int32_t>(words) + 1;
    uint32_t sizeClass = g.ld32(b + 4);
    for (int32_t i = static_cast<int32_t>(g.ld32(b + 8)); i < k1;)
    {
        i <<= 1;
        ++sizeClass;
    }
    const uint32_t b1 = jal(rdram, ctx, runtime, 0x29F9D0u, {b, sizeClass}); // Balloc
    const uint32_t x = b1 + 0x14;
    uint32_t from = x + words * 4, to = from + static_cast<uint32_t>(n) * 4;
    const uint32_t bits = k & 31;
    if (bits != 0)
    {
        const uint32_t back = 32 - bits;
        from -= 4;
        uint32_t w = g.ld32(from);
        const uint32_t carry = w >> back;
        if (carry != 0)
            ++k1;
        g.st32(to, carry);
        while (x < from)
        {
            from -= 4;
            const uint32_t lower = g.ld32(from);
            to -= 4;
            g.st32(to, (w << bits) | (lower >> back));
            w = lower;
        }
        to -= 4;
        g.st32(to, w << bits);
    }
    else
    {
        do
        {
            from -= 4;
            to -= 4;
            g.st32(to, g.ld32(from));
        } while (x < from);
    }
    while (x < to)
    {
        to -= 4;
        g.st32(to, 0);
    }
    g.st32(b1 + 0x10, static_cast<uint32_t>(k1 - 1));
    ret(ctx, b1);
}
