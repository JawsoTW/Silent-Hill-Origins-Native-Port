// 0x1EC0B8 GetChildRoot(obj): with p = obj->+0x20->+0x18: p->+0x20->+0, or 0 when p is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC0B8, GetChildRoot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(g.ld32(arg(ctx, 0) + 0x20) + 0x18);
    ret(ctx, p == 0 ? 0 : g.ld32(g.ld32(p + 0x20)));
}
