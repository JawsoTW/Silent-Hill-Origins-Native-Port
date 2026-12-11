// 0x1E61C8 SetTriple_1E61C8(p, a, b, c): p {+0 a, +4 b, +8 c}; returns p (all 64 bits of a0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E61C8, SetTriple_1E61C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(p), arg(ctx, 1));
    g.st32(static_cast<uint32_t>(p) + 4u, arg(ctx, 2));
    g.st32(static_cast<uint32_t>(p) + 8u, arg(ctx, 3));
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
