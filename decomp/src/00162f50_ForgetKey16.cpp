// 0x162F50 ForgetKey16(obj, key): key = 4 words; clears the pointer of each of the obj->+0x648C
// entries at obj + 0x100C (0x2C bytes each) whose 16 bytes it points to are key; then of the (byte) obj->+0x1008
// keys at obj + 8 (16 bytes each), zeroes the first that is key and returns whether more come after it; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162F50, ForgetKey16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    auto same = [&](uint32_t p) {
        for (uint32_t k = 0; k < 16; k += 4)
            if (g.ld32(p + k) != g.ld32(key + k))
                return false;
        return true;
    };
    uint32_t v0 = g.ld32(obj + 0x648C);
    if (v0 != 0)
    {
        for (uint32_t i = 0; i < g.ld32(obj + 0x648C); ++i)
        {
            const uint32_t e = obj + 0x100C + i * 0x2C;
            const uint32_t p = g.ld32(e);
            if (p != 0 && same(p))
                g.st32(e, 0);
        }
    }
    const uint32_t m = g.ld8(obj + 0x1008);
    if (m == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < m;)
    {
        const uint32_t e = obj + 8 + i * 0x10;
        ++i;
        if (same(e))
        {
            g.st32(e + 0xC, 0);
            g.st32(e + 0, 0);
            g.st32(e + 4, 0);
            g.st32(e + 8, 0);
            ret(ctx, i < m ? 1u : 0u);
            return;
        }
    }
    ret(ctx, 0);
}
