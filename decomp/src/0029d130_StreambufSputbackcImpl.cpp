// 0x29D130 StreambufSputbackcImpl(sb, c) (C++ library, streambuf::sputbackc): when there is room before gptr (+4,
// above eback +0xC) and the character there is c (& 0xFF), steps gptr back and takes that character; otherwise
// asks pbackfail (jump table +0x50, entry +0x2C) with (sb, c). Unless the result is EOF (-1, whole register) clears
// the EOF flag (0x10) of sb's flags (+0). Returns the result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D130, StreambufSputbackcImpl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u), eback = g.ld32(sb + 0xCu);
    const uint32_t c = arg(ctx, 1) & 0xFFu;
    uint64_t result;
    bool fromBuffer = false;
    if (eback < gptr)
    {
        const uint8_t before = g.ld8(gptr - 1u);
        if (before == c)
        {
            g.st32(sb + 4u, gptr - 1u);
            result = before;
            fromBuffer = true;
        }
    }
    if (!fromBuffer)
    {
        const uint32_t table = g.ld32(sb + 0x50u);
        const uint32_t pbackfail = g.ld32(table + 0x2Cu);
        setReg(ctx, 3, table);
        setReg(ctx, 2, pbackfail);
        call(rdram, ctx, runtime, pbackfail, {sb});
        result = reg64(ctx, 2);
    }
    setReg(ctx, 3, 0xFFFFFFEFu);
    if (result != ~0ull)
        g.st32(sb, g.ld32(sb) & ~0x10u);
    setReg64(ctx, 4, result);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
