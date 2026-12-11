// 0x137690 FindAndReport_137690(unused, key): FindByKey16_2018F0 (0x2018F0)(key, &found, 0, &extra); when
// that finds it, the function at 0x7310B0 is called with (the text at 0x68DF10, found); returns what the last call
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137690, FindAndReport_137690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 6, 0);
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 7, frame.at(4));
    const uint32_t hit = call(rdram, ctx, runtime, 0x2018F0u);
    setReg(ctx, 3, 0x730000u);
    if (hit != 0)
    {
        const uint32_t fn = g.ld32(0x7310B0u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {0x68DF10u, g.ld32(frame.at(0))});
    }
    retVoid(ctx);
}
