// 0x205D50 SetTable702D28(value, value2): the index-th word of the table at 0x702D28 = value (v0 = the table
// address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205D50, SetTable702D28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    g.st32(0x702D28u + (value << 2), value2);
    ret(ctx, 0x702D28u);
}
