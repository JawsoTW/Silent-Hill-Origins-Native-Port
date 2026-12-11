// 0x205D68 GetOrDefault_702D28(i): the word i of the table at 0x702D28, or 0x6A3EA0 when that is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205D68, GetOrDefault_702D28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = g.ld32((arg(ctx, 0) << 2) + 0x702D28u);
    ret(ctx, v != 0 ? v : 0x6A3EA0u);
}
