// 0x1B22E8 Global33830CHas198(): 1 when the object at 0x33830C has a word set at +0x198, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B22E8, Global33830CHas198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(g.ld32(0x33830Cu) + 0x198) != 0 ? 1u : 0u);
}
