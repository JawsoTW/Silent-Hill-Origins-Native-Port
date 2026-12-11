// 0x2EBBE8 GetFormat30 (obj, desc): desc = {0x30, 1, 1} (+0, +8, +4 order); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBBE8, GetFormat30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 1);
    g.st32(desc + 0, 0x30);
    g.st32(desc + 8, 1);
    g.st32(desc + 4, 1);
    ret(ctx, arg(ctx, 0));
}
