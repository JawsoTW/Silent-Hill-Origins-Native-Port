// 0x274B58 MapModeTo08(src, dst): dst+8 = 2 / 4 / 5 / 6 for src's mode (+0xC) 0 / 1 / 2 / 3; other modes leave it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274B58, MapModeTo08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = g.ld32(arg(ctx, 0) + 0xCu);
    const uint32_t dst = arg(ctx, 1);
    setReg(ctx, 3, mode);
    static const uint32_t kMapped[4] = {2, 4, 5, 6};
    if (mode < 4u)
    {
        g.st32(dst + 8u, kMapped[mode]);
        return ret(ctx, kMapped[mode]);
    }
    return ret(ctx, 6);
}
