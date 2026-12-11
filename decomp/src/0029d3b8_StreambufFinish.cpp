// 0x29D3B8 StreambufFinish(...) (C++ library): runs 0x29D270 and then 0x29D358 (a tail call) with whatever argument
// registers the first leaves, returning what the second returns. ra is kept in the game's frame meanwhile.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D3B8, StreambufFinish, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t returnTo = reg64(ctx, 31);
    {
        Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
        g.st64(stackFrame.at(0), returnTo); // sd ra
        call(rdram, ctx, runtime, 0x29D270u);
        setReg64(ctx, 31, g.ld64(stackFrame.at(0)));
    }
    call(rdram, ctx, runtime, 0x29D358u); // j: sp back up, ra the caller's
    ctx->pc = reg(ctx, 31);
}
