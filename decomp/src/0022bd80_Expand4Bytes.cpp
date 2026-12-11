// 0x22BD80 Expand4Bytes(p): looks up each of the 4 bytes at p (shifted right by 8 - the value at gp-0x7C08) in the
// 64-bit table at 0x702E70 and merges them: (t[b0] << 3) | (t[b1] << 2) | (t[b2] << 1) | t[b3]. 64-bit result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22BD80, Expand4Bytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t shift = (8u - g.ld32(reg(ctx, 28) - 0x7C08u)) & 31u;
    auto t = [&](uint32_t i) { return g.ld64(0x702E70u + ((g.ld8(p + i) >> shift) << 3)); };
    setReg64(ctx, 2, (t(0) << 3) | (t(1) << 2) | (t(2) << 1) | t(3));
    retVoid(ctx);
}
