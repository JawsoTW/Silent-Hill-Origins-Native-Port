// 0x29D1B0 StreambufSungetc(sb) (C++ library, std::streambuf::sungetc()): if gptr (+4) is above eback (+0xC),
// steps gptr back one and returns that character (unsigned); otherwise returns the virtual pbackfail(sb, EOF)
// (jump table at +0x50, slot +0x2C). Unless the result is EOF (-1), clears the EOF flag (0x10) in the flags (+0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D1B0, StreambufSungetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u), eback = g.ld32(sb + 0xCu);
    uint64_t result;
    if (eback < gptr)
    {
        g.st32(sb + 4u, gptr - 1u);
        result = g.ld8(gptr - 1u);
    }
    else
    {
        const uint32_t jumpTable = g.ld32(sb + 0x50u);
        setReg(ctx, 4, sb);
        setReg64(ctx, 5, ~0ull);
        call(rdram, ctx, runtime, g.ld32(jumpTable + 0x2Cu));
        result = reg64(ctx, 2);
    }
    setReg64(ctx, 3, static_cast<uint64_t>(-0x11ll));
    if (result != ~0ull)
        g.st32(sb, g.ld32(sb) & ~0x10u);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
