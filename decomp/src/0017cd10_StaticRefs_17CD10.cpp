// 0x17CD10 StaticRefs_17CD10(initialize, priority): the static init / destroy of the ten refs 0x6BF8E8..0x6BF930
// (8 bytes each). Only for priority 0xFFFF: initialize != 0 clears them (ClearRef 0x1FEF98, first to last), else
// deletes them (DeletingDtor_1FEFB0 0x1FEFB0 with 2, last to first).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17CD10, StaticRefs_17CD10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    const uint32_t initialize = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
        return retVoid(ctx);
    if (initialize != 0)
    {
        for (uint32_t ref = 0x6BF8E8u; ref <= 0x6BF930u; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (uint32_t ref = 0x6BF930u; ref >= 0x6BF8E8u; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
