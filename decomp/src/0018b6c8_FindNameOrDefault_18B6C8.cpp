// 0x18B6C8 FindNameOrDefault_18B6C8(key): func_18A2A8 (0x18A2A8)(key, &found, 0); when that returns non-zero,
// returns found->+0x44, else the default at 0x698E18
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B6C8, FindNameOrDefault_18B6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t found = frame.at(0);
    setReg64(ctx, 6, 0);
    setReg(ctx, 5, found);
    const uint32_t hit = call(rdram, ctx, runtime, 0x18A2A8u);
    const uint32_t item = g.ld32(found);
    setReg(ctx, 3, item);
    if (hit != 0)
        setReg(ctx, 2, g.ld32(item + 0x44));
    else
        setReg(ctx, 2, 0x698E18u);
    retVoid(ctx);
}
