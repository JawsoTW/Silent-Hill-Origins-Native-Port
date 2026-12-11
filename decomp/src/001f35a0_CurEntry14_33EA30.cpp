// 0x1F35A0 CurEntry14_33EA30(): &table at 0x33EA30 [word at 0x33EAC4], entries 0x14 bytes.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F35A0, CurEntry14_33EA30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAC4u) * 0x14u + 0x33EA30u);
}
