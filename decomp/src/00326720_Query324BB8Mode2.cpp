// 0x326720 Query324BB8Mode2 (x): 0 while the word at 0x6875F4 is negative; else as Query324BB8Small (0x3266B0) with mode 2, returning -1
// on failure
#include "decomp_d.h"

PS2X_DECOMP(0x326720, Query324BB8Mode2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (static_cast<int32_t>(g.ld32(0x6875F4u)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x30);
    g.st32(0x72D340u, arg(ctx, 0));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 4u);
    setReg(ctx, 9, 0x72D300u);
    setReg(ctx, 10, 4u);
    setReg(ctx, 11, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324BB8u, {0x72D2C0u, 2u, 0u, 0x72D340u});
    ret(ctx, static_cast<int32_t>(r) >= 0 ? g.ld32(0x72D300u) : 0xFFFFFFFFu);
}
