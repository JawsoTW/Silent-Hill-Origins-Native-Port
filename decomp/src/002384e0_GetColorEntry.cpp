// 0x2384E0 GetColorEntry(out, i): copies 24 bytes to out: entry i of the table at 0x5C0478 (24 bytes each), or for
// i = -1 the one at 0x703C90. Returns 1, or 0 (nothing copied) if i is not in -1..89.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2384E0, GetColorEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), i = arg(ctx, 1);
    if (!(i + 1 < 0x5B))
        return ret(ctx, 0);
    const uint32_t src = static_cast<int32_t>(i) < 0 ? 0x703C90u : 0x5C0478u + i * 0x18u;
    uint8_t buf[24];
    for (uint32_t k = 0; k < 24; ++k)
        buf[k] = g.ld8(src + k);
    for (uint32_t k = 0; k < 24; ++k)
        g.st8(out + k, buf[k]);
    ret(ctx, 1);
}
