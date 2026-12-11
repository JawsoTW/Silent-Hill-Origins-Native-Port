// 0x165850 GetField4IfField0(_, p): p->+4 when p->+0 is set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165850, GetField4IfField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    ret(ctx, g.ld32(p) == 0 ? 0 : g.ld32(p + 4));
}
