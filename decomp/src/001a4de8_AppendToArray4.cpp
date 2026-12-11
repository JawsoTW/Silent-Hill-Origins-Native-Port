// 0x1A4DE8 AppendToArray4(obj, value): adds value to the array at obj+4 (count at +0); returns the address of the
// slot minus 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4DE8, AppendToArray4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = obj + (g.ld32(obj) << 2);
    g.st32(t1 + 4, value);
    const uint32_t t2 = g.ld32(obj) + 1;
    g.st32(obj, t2);
    ret(ctx, t1);
}
