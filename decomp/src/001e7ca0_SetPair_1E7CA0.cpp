// 0x1E7CA0 SetPair_1E7CA0(p, a, b): p {+0 a, +4 b}; returns p (all 64 bits of a0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E7CA0, SetPair_1E7CA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(p), arg(ctx, 1));
    g.st32(static_cast<uint32_t>(p) + 4u, arg(ctx, 2));
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
