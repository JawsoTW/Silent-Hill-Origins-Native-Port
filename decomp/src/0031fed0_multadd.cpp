// 0x31FED0 multadd (ptr, b, m, a) (newlib dtoa): b = b * m + a on the 16-bit halves of each 32-bit word; a carry out of the top word is
// appended (growing b first, when it is full, by Balloc 0x31FDF0(ptr, k + 1), memcpy 0x1D7F70 and Bfree 0x31FE98);
// returns b
#include "decomp_d.h"

PS2X_DECOMP(0x31FED0, multadd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t ptr = arg(ctx, 0), m = arg(ctx, 2);
    uint32_t b = arg(ctx, 1), carry = arg(ctx, 3);
    const int32_t wds = static_cast<int32_t>(g.ld32(b + 0x10));
    uint32_t x = b + 0x14;
    int32_t i = 0;
    do
    {
        const uint32_t xi = g.ld32(x);
        ++i;
        const uint32_t y = (xi & 0xFFFF) * m + carry;
        const uint32_t z = (xi >> 16) * m + (y >> 16);
        carry = z >> 16;
        g.st32(x, (z << 16) + (y & 0xFFFF));
        x += 4;
    } while (i < wds);
    if (carry != 0)
    {
        if (!(wds < static_cast<int32_t>(g.ld32(b + 8))))
        {
            const uint32_t b1 = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, g.ld32(b + 4) + 1});
            jal(rdram, ctx, runtime, 0x1D7F70u, {b1 + 0xC, b + 0xC, (g.ld32(b + 0x10) << 2) + 8});
            jal(rdram, ctx, runtime, 0x31FE98u, {ptr, b});
            b = b1;
        }
        g.st32(b + 0x14 + (static_cast<uint32_t>(wds) << 2), carry);
        g.st32(b + 0x10, static_cast<uint32_t>(wds + 1));
    }
    ret(ctx, b);
}
