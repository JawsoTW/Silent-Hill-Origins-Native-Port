// 0x324DB8 OwnerMatches324DB8 (h): 1 when h->+0 is set, h->+4 equals its +0x18 and bit 1 of its +0x10 is set, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x324DB8, OwnerMatches324DB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 0), o = g.ld32(h);
    ret(ctx, (o != 0 && g.ld32(h + 4) == g.ld32(o + 0x18) && (g.ld32(o + 0x10) & 1u) != 0) ? 1u : 0u);
}
