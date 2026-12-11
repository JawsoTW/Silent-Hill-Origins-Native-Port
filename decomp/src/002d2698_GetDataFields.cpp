// 0x2D2698 GetDataFields (obj, &first): *first = obj->+0x40->+0xC; returns obj->+0x40->+0x10 (the pointer read again)
#include "decomp_d.h"

PS2X_DECOMP(0x2D2698, GetDataFields, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 1), g.ld32(g.ld32(obj + 0x40) + 0xC));
    ret(ctx, g.ld32(g.ld32(obj + 0x40) + 0x10));
}
