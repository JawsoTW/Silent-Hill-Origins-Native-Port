// 0x323C20 Table72A1C0 (i): the word at 0x72A1C0 + i * 4
#include "decomp_d.h"

PS2X_DECOMP(0x323C20, Table72A1C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32((arg(ctx, 0) << 2) + 0x72A1C0u));
}
