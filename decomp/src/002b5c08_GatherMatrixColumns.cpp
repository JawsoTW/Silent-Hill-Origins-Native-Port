// 0x2B5C08 GatherMatrixColumns (out, base, index): copies 24 floats from the 32-byte-strided table at base + index*32 into out, transposed:
// out[row*4 + k] = table[k*16 + column] for the columns 0, 1, 2, 4, 5, 6 (skipping 3) and k 0-3 (rows 0x40 bytes apart). Returns the
// table address (f0 is left with the last float copied but one)
#include "decomp_d.h"

PS2X_DECOMP(0x2B5C08, GatherMatrixColumns, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint32_t table = arg(ctx, 1) + (arg(ctx, 2) << 5);
    uint32_t last = 0, beforeLast = 0;
    const uint32_t columns[6] = {0, 1, 2, 4, 5, 6};
    for (uint32_t row = 0; row < 6; ++row)
        for (uint32_t k = 0; k < 4; ++k)
        {
            const uint32_t v = g.ld32(table + k * 0x40 + columns[row] * 4);
            g.st32(out + (row * 4 + k) * 4, v);
            beforeLast = last;
            last = v;
        }
    // the game copies through f0 and f1 alternately: f0 ends with out[22], f1 with out[23]
    std::memcpy(&ctx->f[0], &beforeLast, 4);
    std::memcpy(&ctx->f[1], &last, 4);
    ret(ctx, table);
}
