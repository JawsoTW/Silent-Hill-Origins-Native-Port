// 0x10E398 SetFieldCOnce(obj): obj+0xC = 1 if it was 0; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E398, SetFieldCOnce, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xC) == 0)
        g.st32(obj + 0xC, 1);
    ret(ctx, 1);
}
