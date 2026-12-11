// 0x1018D8 SetFlag4000(obj, off): bit 0x4000 of the word obj+0xEC points to is set when off is 0, cleared otherwise;
// returns that pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1018D8, SetFlag4000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = g.ld32(g.ld32(obj + 0xEC));
    const uint32_t changed = reg64(ctx, 5) == 0 ? flags | 0x4000u : flags & ~0x4000u;
    const uint32_t p = g.ld32(obj + 0xEC);
    g.st32(p, changed);
    ret(ctx, p);
}
