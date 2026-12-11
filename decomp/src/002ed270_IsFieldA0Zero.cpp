// 0x2ED270 IsFieldA0Zero (obj, unused, &out): *out = 1 if obj->+0xA0 is 0, else 0; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ED270, IsFieldA0Zero, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0xA0) == 0 ? 1u : 0u);
    ret(ctx, obj);
}
