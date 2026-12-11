// 0x1F3638 IsGlobal33EABCSet(): 1 when the word at 0x33EABC is not 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3638, IsGlobal33EABCSet, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EABCu) != 0 ? 1u : 0u);
}
