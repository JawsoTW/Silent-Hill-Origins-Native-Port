// 0x2EA150 GetPropF44_2EA150 (obj, unused, &out): *out = obj->+0xF44; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EA150, GetPropF44_2EA150, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0xF44));
    ret(ctx, obj);
}
