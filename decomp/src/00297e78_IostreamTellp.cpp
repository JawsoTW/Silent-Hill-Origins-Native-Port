// 0x297E78 IostreamTellp(stream): 0x29E808(the stream's streambuf, 0, 1, 1) (seek by 0 from the current place, which = 1); sets the
// fail bit (4) of the ios state byte (+0x1A) when that gives -1; returns the position.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297E78, IostreamTellp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29E808u, {g.ld32(ios), 0, 1, 1});
    const uint64_t pos = reg64(ctx, 2);
    setReg64(ctx, 4, pos);
    if (pos == ~0ull)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    setReg64(ctx, 2, pos);
    ctx->pc = reg(ctx, 31);
}
