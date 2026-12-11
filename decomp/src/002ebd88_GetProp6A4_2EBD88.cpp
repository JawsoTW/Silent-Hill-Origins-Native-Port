// 0x2EBD88 GetProp6A4_2EBD88 (obj, unused, &out): *out = obj->+0x6A4; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBD88, GetProp6A4_2EBD88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0x6A4));
    ret(ctx, obj);
}
