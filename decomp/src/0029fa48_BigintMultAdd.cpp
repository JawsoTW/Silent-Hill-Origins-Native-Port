// 0x29FA48 BigintMultAdd(b, m, a) (dtoa): b = b * m + a on the big integer b (word count +0x10, max words +8, size
// class +4, words from +0x14), 16 bits at a time; a carry left over goes in a new top word, after 0x29F9D0(b, k + 1)
// has made a bigger copy when b is full. Returns b (or the copy).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29FA48, BigintMultAdd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    uint32_t b = arg(ctx, 0);
    const uint32_t m = arg(ctx, 1);
    uint32_t carry = arg(ctx, 2);
    const int32_t words = static_cast<int32_t>(g.ld32(b + 0x10u));
    uint32_t x = b + 0x14u;
    int32_t i = 0;
    do // at least one word, as in the game
    {
        const uint32_t xi = g.ld32(x);
        const uint32_t y = (xi & 0xFFFFu) * m + carry;
        const uint32_t z = (xi >> 16) * m + (y >> 16);
        carry = z >> 16;
        g.st32(x, (z << 16) + (y & 0xFFFFu));
        x += 4;
    } while (++i < words);
    if (carry != 0)
    {
        if (words >= static_cast<int32_t>(g.ld32(b + 8u)))
        {
            // the loop's registers as the game leaves them: a2 = the last loop test, a3 = past the words, t0..t3
            setReg(ctx, 6, 0);
            setReg(ctx, 7, x);
            setReg(ctx, 8, b);
            setReg(ctx, 9, m);
            setReg(ctx, 10, static_cast<uint32_t>(i));
            setReg(ctx, 11, b + 0x14u);
            b = call(rdram, ctx, runtime, 0x29F9D0u, {b, g.ld32(b + 4u) + 1u});
        }
        g.st32(b + 0x14u + static_cast<uint32_t>(words) * 4u, carry);
        g.st32(b + 0x10u, static_cast<uint32_t>(words + 1));
    }
    return ret(ctx, b);
}
