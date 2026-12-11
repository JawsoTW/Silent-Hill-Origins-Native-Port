// 0x3061F0 Log2(x): the number of the highest bit set in x (floor of log2), or -1 for 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3061F0, Log2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t x = arg(ctx, 0);
    if (x == 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t n = 0;
    for (x >>= 1; x != 0; x >>= 1)
        ++n;
    ret(ctx, n);
}
