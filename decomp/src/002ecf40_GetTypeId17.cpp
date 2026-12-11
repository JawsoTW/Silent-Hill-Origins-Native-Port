// 0x2ECF40 GetTypeId17 (obj, &out): *out = 0x17 (a type id); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ECF40, GetTypeId17, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 1), 0x17);
    ret(ctx, arg(ctx, 0));
}
