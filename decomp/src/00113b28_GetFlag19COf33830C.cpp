// 0x113B28 GetFlag19COf33830C(): +0x19C of the object held at 0x33830C, or 1 when there is none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113B28, GetFlag19COf33830C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x33830Cu);
    ret(ctx, p == 0 ? 1 : g.ld32(p + 0x19C));
}
