// 0x2D5570 PoolSize2D5570 (n): bytes for a pool of n 0x28-byte items: the items rounded up to 16, + 0x10, + a table of p words
// rounded up to 16, p = 1 doubled once per bit of n / 2
#include "decomp_d.h"

PS2X_DECOMP(0x2D5570, PoolSize2D5570, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t n = arg(ctx, 0);
    const uint32_t items = ((n * 0x28u + 0xF) & 0xFFFFFFF0u) + 0x10;
    uint32_t slots = 1;
    for (uint32_t m = n >> 1; m != 0; m >>= 1)
        slots <<= 1;
    ret(ctx, items + (((slots << 2) + 0xF) & 0xFFFFFFF0u));
}
