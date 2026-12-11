// 0x162E78 FindSameEntry2C(obj, key): of obj's entries (count at +0x648C, 0x2C bytes each from +0x100C), the first that
// matches key: same +0x28 word, +0x24 byte (n), +0 word and n * 4 bytes from +4. Returns it, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162E78, FindSameEntry2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(obj + 0x648C);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t k28 = g.ld32(key + 0x28);
    uint32_t e = obj + 0x100C;
    for (uint32_t i = 0; i < count; ++i, e += 0x2C)
    {
        if (g.ld32(e + 0x28) != k28 || g.ld8(key + 0x24) != g.ld8(e + 0x24) || g.ld32(key) != g.ld32(e))
            continue;
        const uint32_t n = g.ld8(key + 0x24);
        uint32_t j = 0;
        while (j < n * 4 && g.ld8(key + 4 + j) == g.ld8(e + 4 + j))
            ++j;
        if (j == n * 4)
            return ret(ctx, e);
    }
    ret(ctx, 0);
}
