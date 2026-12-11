// 0x19FF10 HasNextNext(obj, p): *out = 1 when obj->+4->+4 is not 0, else 0; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19FF10, HasNextNext, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    const uint32_t t1 = g.ld32(obj + 4);
    const uint32_t t2 = g.ld32(t1 + 4) != 0 ? 1u : 0u;
    g.st32(p, t2);
    ret(ctx, t2);
}
