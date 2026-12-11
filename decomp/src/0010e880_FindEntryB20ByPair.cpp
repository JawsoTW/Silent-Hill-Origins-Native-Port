// 0x10E880 FindEntryB20ByPair(obj, key): the first of the 64 0x1C-byte entries from obj+0xB20 whose +0 and +4 are
// key[0] and key[1], or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E880, FindEntryB20ByPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    const uint32_t k0 = g.ld32(key);
    uint32_t e = arg(ctx, 0) + 0xB20;
    for (int i = 0; i < 64; ++i, e += 0x1C)
        if (g.ld32(e) == k0 && g.ld32(e + 4) == g.ld32(key + 4))
            return ret(ctx, e);
    ret(ctx, 0);
}
