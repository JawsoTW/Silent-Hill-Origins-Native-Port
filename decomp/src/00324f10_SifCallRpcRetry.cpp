// 0x324F10 SifCallRpcRetry (a0..t3, stack args s0, s1): calls 0x324BB8 (SifCallRpc) with the same eight register arguments and the first stack
// argument, up to 101 times: returns 0 once the result is not negative; returns 1 at once when the second stack argument is
// set (no retry); else waits (0x322160(wait * 1000), wait 1, 2, 4 .. 128) and tries again; 1 when every try failed
#include "decomp_d.h"

PS2X_DECOMP(0x324F10, SifCallRpcRetry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t callerArgs = frame.at(0xC0); // the caller's outgoing stack arguments
    g.st32(frame.at(0x10), arg(ctx, 0));
    g.st32(frame.at(0x14), arg(ctx, 1));
    const uint64_t a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10),
                   t3 = reg64(ctx, 11);
    uint32_t wait = 1, failed = 0;
    for (int tries = 0; tries < 101; ++tries)
    {
        g.st32(frame.at(0), g.ld32(callerArgs));
        setReg(ctx, 4, g.ld32(frame.at(0x10)));
        setReg(ctx, 5, g.ld32(frame.at(0x14)));
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
        failed = jal(rdram, ctx, runtime, 0x324BB8u) >> 31;
        if (failed == 0 || g.ld32(callerArgs + 8) != 0)
            break;
        jal(rdram, ctx, runtime, 0x322160u, {wait * 1000u});
        if (static_cast<int32_t>(wait) < 0x7F)
            wait <<= 1;
    }
    ret(ctx, failed);
}
