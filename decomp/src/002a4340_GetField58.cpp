// 0x2A4340 GetField58 (obj): returns obj->+0x58
#include "decomp_d.h"

PS2X_DECOMP(0x2A4340, GetField58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x58));
}
