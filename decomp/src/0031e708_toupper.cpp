// 0x31E708 toupper(c): c - 0x20 when newlib's character table (0x6B11D0) marks c lower case, else c (the whole
// register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x31E708, toupper, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t c = arg(ctx, 0);
    if ((g.ld8(0x6B11D1u + c) & 2) == 0)
    {
        setReg64(ctx, 2, reg64(ctx, 4)); // not lower case: c unchanged (the whole register)
        return retVoid(ctx);
    }
    ret(ctx, c - 0x20);
}
