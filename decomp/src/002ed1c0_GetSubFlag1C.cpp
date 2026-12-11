// 0x2ED1C0 GetSubFlag1C (obj, unused, &out): *out = bit 0 of obj->+0x30->+0x1C; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED1C0, GetSubFlag1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(g.ld32(obj + 0x30) + 0x1C) & 1);
    ret(ctx, obj);
}
