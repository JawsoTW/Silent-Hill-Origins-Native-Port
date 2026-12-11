// 0x2D7338 ClearSlotAtGlobalOffset (base): clears the word at base + (gp-0x74D4 word); returns base
#include "decomp_d.h"

PS2X_DECOMP(0x2D7338, ClearSlotAtGlobalOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0);
    g.st32(base + g.ld32(reg(ctx, 28) - 0x74D4), 0);
    ret(ctx, base);
}
