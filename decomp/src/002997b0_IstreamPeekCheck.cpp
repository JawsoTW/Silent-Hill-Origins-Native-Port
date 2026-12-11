// 0x2997B0 IstreamPeekCheck(is) (C++ library): takes the next character from the stream's buffer (ios at +0, its
// streambuf at ios+0) with 0x2979C0 and puts it straight back (0x29B878 sputbackc, with the character as a signed
// byte). At end of file (-1) sets eof|fail (3) in the ios state byte (+0x1A) and returns 0; otherwise returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2997B0, IstreamPeekCheck, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t is = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2979C0u, {g.ld32(g.ld32(is))});
    const uint64_t c = reg64(ctx, 2);
    setReg64(ctx, 5, c);
    if (c == ~0ull)
    {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | 3u);
        return ret(ctx, 0);
    }
    const uint32_t ios = g.ld32(is);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29B878u,
         {g.ld32(ios), static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(c))))});
    return ret(ctx, 1);
}
