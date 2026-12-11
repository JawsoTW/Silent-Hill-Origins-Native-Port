// 0x2018F0 FindByKey16(key, out14, out1C, out10): looks up a 16-byte key (4 words) in the 64-bucket hash table at
// 0x5C0170 (bucket = sum of the words & 63; entries chained by +8, key at +0x28). Found: the entry's words +0x14,
// +0x1C, +0x10 go to whichever out pointers aren't 0, and the entry is returned; else 0. (Name is a guess.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2018F0, FindByKey16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), out14 = arg(ctx, 1), out1C = arg(ctx, 2), out10 = arg(ctx, 3);
    const uint32_t k[4] = {g.ld32(key), g.ld32(key + 4), g.ld32(key + 8), g.ld32(key + 12)};
    const uint32_t bucket = (k[0] + k[1] + k[2] + k[3]) & 63u;
    for (uint32_t e = g.ld32(0x5C0170u + bucket * 4); e != 0; e = g.ld32(e + 8))
    {
        if (g.ld32(e + 0x28) != k[0] || g.ld32(e + 0x2C) != k[1] || g.ld32(e + 0x30) != k[2] ||
            g.ld32(e + 0x34) != k[3])
            continue;
        if (out14)
            g.st32(out14, g.ld32(e + 0x14));
        if (out10)
            g.st32(out10, g.ld32(e + 0x10));
        if (out1C)
            g.st32(out1C, g.ld32(e + 0x1C));
        return ret(ctx, e);
    }
    ret(ctx, 0);
}
