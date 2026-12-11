// 0x323F00 SetGlobalPair72A02C(value, value2): the words at 0x72A030 / 0x72A02C = b, a; returns the old 0x72A02C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x323F00, SetGlobalPair72A02C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    const uint32_t t1 = g.ld32(0x72A02Cu);
    g.st32(0x72A030u, value2);
    g.st32(0x72A02Cu, value);
    ret(ctx, t1);
}
