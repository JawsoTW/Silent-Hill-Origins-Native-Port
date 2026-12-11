// 0x15D078 SetWordNonZero(obj, value): *p = value; returns 1 when value (the whole register) is not 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D078, SetWordNonZero, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    ret(ctx, reg64(ctx, 5) != 0 ? 1u : 0u);
}
