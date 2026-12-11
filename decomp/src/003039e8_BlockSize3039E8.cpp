// 0x3039E8 BlockSize3039E8 (desc, n): bytes for n records over desc's m = desc->+4 entries (0x28 each at desc->+8, each with a
// pointer at +0): 20n + 8mn + 4m, plus for each entry its +0x34 (when nonzero) and 4 * its +0x20, plus 0x30 +
// (n - 1) * 0x1C
#include "decomp_d.h"

PS2X_DECOMP(0x3039E8, BlockSize3039E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t m = g.ld32(desc + 4);
    uint32_t size = (n << 3) + n * 0xCu + ((m * n) << 2) + ((n * m + m) << 2);
    if (m != 0)
    {
        uint32_t p = g.ld32(desc + 8);
        for (uint32_t i = 0; i < m; ++i, p += 0x28)
        {
            const uint32_t e = g.ld32(p);
            const uint32_t extra = g.ld32(e + 0x34);
            if (extra != 0)
                size += extra;
            size += g.ld32(e + 0x20) << 2;
        }
    }
    ret(ctx, size + 0x30 + (n - 1) * 0x1Cu);
}
