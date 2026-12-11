// 0x113F90 GetCurrentField88(obj): +0x88 of the current item: the one obj+0x1A8 points to, or else entry (obj+8) of
// the table at obj+0xD8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113F90, GetCurrentField88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 0x1A8);
    uint32_t cur = p == 0 ? 0 : g.ld32(p);
    if (cur == 0)
        cur = g.ld32(obj + (g.ld32(obj + 8) << 2) + 0xD8);
    ret(ctx, g.ld32(cur + 0x88));
}
