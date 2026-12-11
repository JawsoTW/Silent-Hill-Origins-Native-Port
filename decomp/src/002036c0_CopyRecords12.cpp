// 0x2036C0 CopyRecords12(obj, out): copies the obj+0xC0 (count, read again after each one) 12-byte records from obj
// to out; returns the count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2036C0, CopyRecords12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t out = arg(ctx, 1);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC0u)); ++i, out += 12u)
    {
        const uint32_t src = obj + static_cast<uint32_t>(i) * 12u;
        uint8_t first8[8];
        for (uint32_t k = 0; k < 8; ++k)
            first8[k] = g.ld8(src + k);
        const uint32_t last = g.ld32(src + 8u);
        for (uint32_t k = 0; k < 8; ++k)
            g.st8(out + k, first8[k]);
        g.st32(out + 8u, last);
    }
    ret(ctx, g.ld32(obj + 0xC0u));
}
