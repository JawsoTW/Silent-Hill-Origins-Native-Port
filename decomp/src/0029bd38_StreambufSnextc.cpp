// 0x29BD38 StreambufSnextc(sb) (C++ library): snextc(): steps past the current character and returns the next one
// (unsigned), refilling with underflow (0x29C9D0) when the buffer (gptr +4 .. egptr +8) runs out; EOF (-1) when it
// can't.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BD38, StreambufSnextc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    uint32_t gptr = g.ld32(sb + 4u);
    uint32_t egptr = g.ld32(sb + 8u);
    if (gptr >= egptr)
    {
        call(rdram, ctx, runtime, 0x29C9D0u, {sb});
        if (reg64(ctx, 2) == sext(0xFFFFFFFFu))
            return ret(ctx, 0xFFFFFFFFu);
        gptr = g.ld32(sb + 4u);
        egptr = g.ld32(sb + 8u);
    }
    ++gptr;
    g.st32(sb + 4u, gptr);
    if (gptr >= egptr)
    {
        call(rdram, ctx, runtime, 0x29C9D0u, {sb});
        if (reg64(ctx, 2) == sext(0xFFFFFFFFu))
            return ret(ctx, 0xFFFFFFFFu);
    }
    return ret(ctx, g.ld8(g.ld32(sb + 4u)));
}
