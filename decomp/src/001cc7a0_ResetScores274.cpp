// 0x1CC7A0 ResetScores274(obj): for each of the five scores at obj+0x274: if it is above 0, 0x1CC198(obj, i, 0, 1);
// it is cleared. Each time round also obj+0x294 = 1, obj+0x2A0 = 0, the floats at +0x29C and +0x298 = 0, and if
// obj+0x290 is set, 0x174FF0(obj+0x264 word) and obj+0x290 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC7A0, ResetScores274, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t score = obj + 0x274u + i * 4u;
        setReg(ctx, 5, i);
        setReg64(ctx, 4, obj64);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 1);
        if (static_cast<int32_t>(g.ld32(score)) > 0)
            call(rdram, ctx, runtime, 0x1CC198u);
        g.st32(score, 0);
        g.st32(obj + 0x294u, 1);
        const uint32_t shown = g.ld32(obj + 0x290u);
        g.st32(obj + 0x2A0u, 0);
        g.st32(obj + 0x29Cu, 0);
        g.st32(obj + 0x298u, 0);
        if (shown != 0)
        {
            call(rdram, ctx, runtime, 0x174FF0u, {g.ld32(obj + 0x264u)});
            g.st32(obj + 0x290u, 0);
        }
    }
    ret(ctx, 0);
}
