// 0x2E9DA0 StreamState2E9DA0 (obj): 2 when bit 4 of the word at obj + 0x1300 (read uncached, | 0x20000000) is set, else
// obj->+0xF40
#include "decomp_d.h"

PS2X_DECOMP(0x2E9DA0, StreamState2E9DA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if ((g.ld32(((obj + 0x1080) | 0x20000000u) + 0x280) & 4u) != 0)
    {
        ret(ctx, 2);
        return;
    }
    ret(ctx, g.ld32(obj + 0xF40));
}
