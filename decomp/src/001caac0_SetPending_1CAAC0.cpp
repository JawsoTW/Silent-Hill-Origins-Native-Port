// 0x1CAAC0 SetPending_1CAAC0(obj, value): +0x41C = value; a non-zero value given while +0x41C was 0 also sets +0x418
// = 1 and +0x420 = 0. Returns 1 for a non-zero value (else v0 is left as it was).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CAAC0, SetPending_1CAAC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    if (value != 0)
    {
        if (g.ld32(obj + 0x41Cu) == 0)
        {
            g.st32(obj + 0x420u, 0);
            g.st32(obj + 0x418u, 1);
        }
        g.st32(obj + 0x41Cu, value);
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0x41Cu, value);
    retVoid(ctx);
}
