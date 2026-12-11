// 0x1A8968 GetC_1A8968(obj): returns the word at obj +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8968, GetC_1A8968, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0xCu));
}
