// 0x2EF700 TableWord2EF700 (base, i): the word at base + (gp-0x6F58's word) + i * 4 + 8
#include "decomp_d.h"

PS2X_DECOMP(0x2EF700, TableWord2EF700, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x6F58u) + (arg(ctx, 1) << 2) + 8));
}
