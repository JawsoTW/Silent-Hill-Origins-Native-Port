// 0x29F988 BigintCopy(dst, src): copies a big integer (sign short at +0xE, word count at +0x10, words from +0x14).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F988, BigintCopy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const int32_t count = static_cast<int32_t>(g.ld32(src + 0x10u));
    uint32_t last = g.ld16(src + 0xEu);
    g.st32(dst + 0x10u, static_cast<uint32_t>(count));
    g.st16(dst + 0xEu, static_cast<uint16_t>(last));
    uint32_t from = src + 0x14u, to = dst + 0x14u;
    int32_t left = count - 1;
    while (left >= 0)
    {
        last = g.ld32(from);
        left--;
        from += 4u;
        g.st32(to, last);
        to += 4u;
    }
    setReg(ctx, 3, static_cast<uint32_t>(left));
    setReg(ctx, 5, from);
    setReg(ctx, 6, to);
    return ret(ctx, last);
}
