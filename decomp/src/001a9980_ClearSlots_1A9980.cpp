// 0x1A9980 ClearSlots_1A9980(obj): zeroes the first count words of the array at obj +4 (count at obj +0x204), then
// sets the count to 0. Leaves a0 = obj +4 and a1 = the old count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9980, ClearSlots_1A9980, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = arg(ctx, 0) + 4u;
    setReg(ctx, 4, slots);
    uint32_t i = 0;
    setReg(ctx, 2, g.ld32(slots + 0x200u));
    if (g.ld32(slots + 0x200u) != 0u)
    {
        do
        {
            g.st32(slots + 4u * i, 0u);
            ++i;
        } while (i < g.ld32(slots + 0x200u));
        setReg(ctx, 2, 0u);
    }
    setReg(ctx, 5, i);
    g.st32(slots + 0x200u, 0u);
    retVoid(ctx);
}
