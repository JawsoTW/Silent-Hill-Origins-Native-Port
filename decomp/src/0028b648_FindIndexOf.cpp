// 0x28B648 FindIndexOf(array {entries, count}, value, outIndex): 1 and *outIndex (if given) = the first index whose
// entry is value; 0 when there is none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28B648, FindIndexOf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), value = arg(ctx, 1), outIndex = arg(ctx, 2);
    uint32_t count = g.ld32(array + 4u);
    uint32_t index = 0;
    setReg(ctx, 3, 0);
    if (count == 0)
        return ret(ctx, 0);
    uint32_t at = g.ld32(array);
    for (;;)
    {
        setReg(ctx, 7, at);
        if (g.ld32(at) == value)
        {
            if (reg64(ctx, 6) != 0)
                g.st32(outIndex, index);
            return ret(ctx, 1);
        }
        count = g.ld32(array + 4u);
        index++;
        setReg(ctx, 3, index);
        at += 4u;
        setReg(ctx, 7, at);
        if (!(index < count))
            return ret(ctx, 0);
    }
}
