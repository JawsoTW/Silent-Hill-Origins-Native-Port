// 0x1CC4B8 SetField264_1CC4B8(obj, value): obj->+0x264 = value (a menu vtable setter).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC4B8, SetField264_1CC4B8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
