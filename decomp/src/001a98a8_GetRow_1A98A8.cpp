// 0x1A98A8 GetRow_1A98A8(grid, row): the word at grid (data) + row * (word at +0x14, the row length in words) * 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A98A8, GetRow_1A98A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0);
    const uint32_t len = g.ld32(grid + 0x14u);
    ret(ctx, g.ld32(grid) + ((arg(ctx, 1) * len) << 2));
}
