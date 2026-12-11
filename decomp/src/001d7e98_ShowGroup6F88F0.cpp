// 0x1D7E98 ShowGroup6F88F0(on, id): only for id 0xFFFF: when on is set, 0x1FEF98(entry) for the 6 entries 8 bytes apart from
// 0x6F88F0 (first to last); when it is 0, 0x1FEFB0(entry, 2) for them from last to first. 0x10-byte frame, return
// address at +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7E98, ShowGroup6F88F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t on = reg64(ctx, 4), id = reg64(ctx, 5);
    Frame f(ctx, 0x10);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 2, 0xFFFFu);
    if (id != 0xFFFFu)
        return retVoid(ctx);
    if (on != 0)
    {
        for (uint32_t i = 0; i < 6; ++i)
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6F88F0u + i * 8u});
    }
    else
    {
        for (uint32_t i = 6; i-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F88F0u + i * 8u, 2u});
    }
    retVoid(ctx);
}
