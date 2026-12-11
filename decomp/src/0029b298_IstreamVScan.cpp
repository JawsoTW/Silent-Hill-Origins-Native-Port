// 0x29B298 IstreamVScan(stream, format, arguments) (C++ library): istream::vscan(): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the values are read by 0x29B348(streambuf, format, arguments, ios) (the caller's varargs list).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B298, IstreamVScan, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), format = arg(ctx, 1), args = arg(ctx, 2);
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
