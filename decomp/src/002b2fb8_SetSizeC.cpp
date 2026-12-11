// 0x2B2FB8 SetSizeC(obj, size): obj+0xC = size, and the total at obj+0x18 has the old size taken off and the new one
// added; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B2FB8, SetSizeC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t old = g.ld32(obj + 0xC);
    if (old != 0)
        g.st32(obj + 0x18, g.ld32(obj + 0x18) - old);
    const uint32_t total = g.ld32(obj + 0x18);
    g.st32(obj + 0xC, size);
    g.st32(obj + 0x18, total + size);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
