// 0x29CC78 StreambufUflow(sb) (C++ library, streambuf::uflow()): calls underflow (jump table +0x1C); if that gives
// EOF (-1, whole register) returns EOF, otherwise returns the character at gptr (+4, unsigned) and moves gptr on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29CC78, StreambufUflow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t table = g.ld32(sb + 0x50u);
    const uint32_t underflow = g.ld32(table + 0x1Cu);
    setReg(ctx, 3, table);
    setReg(ctx, 2, underflow);
    call(rdram, ctx, runtime, underflow);
    if (reg64(ctx, 2) == ~0ull)
    {
        setReg(ctx, 3, 0xFFFFFFFFu);
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t gptr = g.ld32(sb + 4u);
    const uint8_t c = g.ld8(gptr);
    g.st32(sb + 4u, gptr + 1u);
    setReg(ctx, 3, gptr + 1u);
    ret(ctx, c);
}
