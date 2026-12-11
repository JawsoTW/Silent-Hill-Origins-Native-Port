// 0x1819F8 SetChannels_1819F8(x): func_2F88B0 (0x2F88B0)(1, 0x8010, 0x980 | i, x) and the same with 0xA80 | i,
// for i = 0 and 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1819F8, SetChannels_1819F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t x = arg(ctx, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, i | 0x980, x});
        call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, i | 0xA80, x});
    }
    ret(ctx, 0);
}
