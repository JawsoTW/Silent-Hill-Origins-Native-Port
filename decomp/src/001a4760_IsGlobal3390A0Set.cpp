// 0x1A4760 IsGlobal3390A0Set(): 1 when the word at 0x3390A0 is not 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4760, IsGlobal3390A0Set, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x3390A0u) != 0 ? 1u : 0u);
}
