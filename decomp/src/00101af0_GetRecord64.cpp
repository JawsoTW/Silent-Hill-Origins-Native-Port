// 0x101AF0 GetRecord64(obj, index, out): copies the index-th 64-byte record of the table at obj->+0xEC (count +4,
// records +8) to out. Returns 1, or 0 if index is out of range.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101AF0, GetRecord64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = g.ld32(arg(ctx, 0) + 0xEC), index = arg(ctx, 1), out = arg(ctx, 2);
    if (!(index < g.ld32(table + 4)))
        return ret(ctx, 0);
    const uint32_t src = g.ld32(table + 8) + index * 64;
    for (uint32_t half = 0; half < 64; half += 32) // 32 bytes read, then written, as the original
    {
        uint8_t buf[32];
        for (uint32_t i = 0; i < 32; ++i)
            buf[i] = g.ld8(src + half + i);
        for (uint32_t i = 0; i < 32; ++i)
            g.st8(out + half + i, buf[i]);
    }
    ret(ctx, 1);
}
