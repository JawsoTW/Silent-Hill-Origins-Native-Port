// 0x2EBD78 SetProp6A4_2EBD78 (obj, unused, &in): obj->+0x6A4 = *in; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBD78, SetProp6A4_2EBD78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x6A4, g.ld32(arg(ctx, 2)));
    ret(ctx, obj);
}
