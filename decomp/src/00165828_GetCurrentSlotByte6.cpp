// 0x165828 GetCurrentSlotByte6(r, p): byte +6 of slot (byte p+0x28) of the table at p+0x24, or 0 when p+0 is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165828, GetCurrentSlotByte6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    if (g.ld32(p) == 0)
        return ret(ctx, 0);
    const uint32_t slot = g.ld8(p + 0x28);
    ret(ctx, g.ld8(g.ld32(p + 0x24) + (slot << 2) + 6));
}
