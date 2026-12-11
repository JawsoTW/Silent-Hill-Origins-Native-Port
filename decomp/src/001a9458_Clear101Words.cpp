// 0x1A9458 Clear101Words(p): clears 101 words from p (the loop runs from 100 down to 0); returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9458, Clear101Words, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p = reg64(ctx, 4);
    for (uint32_t i = 0; i <= 100; ++i)
        g.st32(static_cast<uint32_t>(p) + i * 4u, 0);
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
