// 0x320598 __lshift (ptr, b, k) (newlib dtoa): b << k bits: a new Bigint big enough (Balloc 0x31FDF0 with b's k grown until maxwds fits),
// k / 32 zero words, then b's words shifted by k % 32 (with the carry word appended when it is not 0) or copied; b is
// freed (Bfree 0x31FE98); returns the new one
#include "decomp_d.h"

PS2X_DECOMP(0x320598, __lshift, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t ptr = arg(ctx, 0), b = arg(ctx, 1);
    const int32_t k = static_cast<int32_t>(arg(ctx, 2));
    const int32_t n = k >> 5;
    int32_t words = n + static_cast<int32_t>(g.ld32(b + 0x10)) + 1;
    uint32_t size = g.ld32(b + 4);
    for (int32_t max = static_cast<int32_t>(g.ld32(b + 8)); max < words; max = static_cast<int32_t>(static_cast<uint32_t>(max) << 1))
        ++size;
    const uint32_t b1 = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, size});
    const uint32_t bits = static_cast<uint32_t>(k) & 0x1F;
    uint32_t to = b1 + 0x14;
    for (int32_t z = n; z > 0; --z)
    {
        g.st32(to, 0);
        to += 4;
    }
    uint32_t from = b + 0x14;
    const uint32_t end = from + (g.ld32(b + 0x10) << 2);
    if (bits != 0)
    {
        uint32_t carry = 0;
        do
        {
            g.st32(to, (g.ld32(from) << bits) | carry);
            to += 4;
            carry = g.ld32(from) >> (32 - bits);
            from += 4;
        } while (from < end);
        if (carry != 0)
            ++words;
        g.st32(to, carry);
    }
    else
        do
        {
            g.st32(to, g.ld32(from));
            from += 4;
            to += 4;
        } while (from < end);
    g.st32(b1 + 0x10, static_cast<uint32_t>(words - 1));
    jal(rdram, ctx, runtime, 0x31FE98u, {ptr, b});
    ret(ctx, b1);
}
