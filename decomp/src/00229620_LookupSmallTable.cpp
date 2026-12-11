// 0x229620 LookupSmallTable(n): for n (low byte) from 1 to 15 returns the signed byte at 0x6AA7E0 + n, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x229620, LookupSmallTable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0) & 0xFFu;
    setReg(ctx, 4, n);
    if (n - 1u >= 0xFu)
        return ret(ctx, 0);
    return ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(0x6AA7E0u + n)))));
}
