// 0x29A3F8 IstreamPrefix(stream) (libio istream::ipfx(1)): when the ios state byte (+0x1A) is not 0, adds bit 2 to it
// and returns 0; else, when there is a tied stream (+4) and the streambuf has nothing to read (+4 == +8), flushes it
// (0x299680); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A3F8, IstreamPrefix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t ios = g.ld32(arg(ctx, 0));
    const uint32_t state = g.ld8(ios + 0x1Au);
    setReg(ctx, 4, ios);
    setReg(ctx, 3, state | 2u);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, 0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie == 0)
        return ret(ctx, 1);
    const uint32_t sb = g.ld32(ios);
    const uint32_t get = g.ld32(sb + 4u), end = g.ld32(sb + 8u);
    setReg(ctx, 4, get);
    setReg(ctx, 3, end);
    if (end != get)
        return ret(ctx, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x299680u, {tie});
    return ret(ctx, 1);
}
