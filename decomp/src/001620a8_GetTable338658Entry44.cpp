// 0x1620A8 GetTable338658Entry44(i): word i at +0x44 of the table pointed to by 0x338658, or 0 when there is none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1620A8, GetTable338658Entry44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(0x338658u);
    ret(ctx, t == 0 ? 0 : g.ld32(t + (arg(ctx, 0) << 2) + 0x44));
}
