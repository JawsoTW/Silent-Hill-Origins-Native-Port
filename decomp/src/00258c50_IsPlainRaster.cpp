// 0x258C50 IsPlainRaster(r): 0 when the type byte (+0) is 8 or 7 and flag 0x1000000 of +8 is set, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258C50, IsPlainRaster, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    const uint32_t type = g.ld8(r);
    setReg(ctx, 5, type);
    if (type == 8)
    {
        setReg(ctx, 3, 0x1000000u);
        if (g.ld32(r + 8u) & 0x1000000u)
            return ret(ctx, 0);
        return ret(ctx, 1);
    }
    if (type == 7)
    {
        const uint32_t flag = g.ld32(r + 8u) & 0x1000000u;
        setReg(ctx, 3, flag);
        setReg(ctx, 4, 0x1000000u);
        return ret(ctx, flag != 0 ? 0u : 1u);
    }
    return ret(ctx, 1);
}
