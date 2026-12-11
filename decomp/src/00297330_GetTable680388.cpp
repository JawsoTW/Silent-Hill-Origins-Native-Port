// 0x297330 GetTable680388(i): word i of the 10-word table at 0x680388, 0 for i >= 10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297330, GetTable680388, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    ret(ctx, reg64(ctx, 4) < 10 ? g.ld32(0x680388u + i * 4) : 0u);
}
