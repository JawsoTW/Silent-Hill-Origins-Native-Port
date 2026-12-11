// 0x17F698 Global3389A4_17F698(): the word at 0x3389A4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F698, Global3389A4_17F698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x3389A4u));
}
