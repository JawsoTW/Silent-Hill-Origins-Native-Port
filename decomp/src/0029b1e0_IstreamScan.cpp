// 0x29B1E0 IstreamScan(stream, format, ...) (C++ library): istream::scan(): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the values are read by 0x29B348(streambuf, format, arguments, ios) (vscan, the arguments saved on
// the stack as the varargs list). Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B1E0, IstreamScan, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: the varargs (a2..t3) are saved at its +0x70
    const uint32_t stream = arg(ctx, 0), format = arg(ctx, 1);
    const uint32_t args = stackFrame.at(0x70);
    for (int i = 0; i < 6; ++i)
        g.st64(args + 8u * i, reg64(ctx, 6 + i));
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        setReg(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x2997B0u) == 0)
            return ret(ctx, stream);
    }
    ios = g.ld32(stream);
    call(rdram, ctx, runtime, 0x29B348u, {g.ld32(ios), format, args, ios});
    return ret(ctx, stream);
}
