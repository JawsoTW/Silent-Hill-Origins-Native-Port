// 0x2EBCC8 GetProp1418_2EBCC8 (obj, unused, &out): *out = obj->+0x1418; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBCC8, GetProp1418_2EBCC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0x1418));
    ret(ctx, obj);
}
