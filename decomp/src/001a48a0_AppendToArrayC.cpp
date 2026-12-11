// 0x1A48A0 AppendToArrayC(obj, value): adds value to the array at obj+0xC (count at +8); returns the address of the
// slot minus 0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A48A0, AppendToArrayC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = obj + (g.ld32(obj + 8) << 2);
    g.st32(t1 + 0xC, value);
    const uint32_t t2 = g.ld32(obj + 8) + 1;
    g.st32(obj + 8, t2);
    ret(ctx, t1);
}
