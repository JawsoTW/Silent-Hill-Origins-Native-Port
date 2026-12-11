// 0x298FC0 OstreamPrefixThen298A78_298FC0(stream, x): when the ios state byte (+0x1A) is 0, flushes the tied stream (+4) if
// there is one (0x299680) and then 0x298A78(stream, x, 0); returns stream. (0x298FC0 and 0x2990C0 are the same code.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x298FC0, OstreamPrefixThen298A78_298FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) == 0)
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 4, tie);
        if (tie != 0)
            call(rdram, ctx, runtime, 0x299680u);
        setReg64(ctx, 5, x);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x298A78u, {stream, static_cast<uint32_t>(x), 0});
    }
    setReg64(ctx, 5, x);
    return ret(ctx, stream);
}
