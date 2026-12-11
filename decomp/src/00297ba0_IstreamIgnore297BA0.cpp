// 0x297BA0 IstreamIgnore297BA0(is, n, delim) (C++ library, istream::ignore): gcount (+4) = 0. A stream in a bad
// state gets failbit and returns; else the tied stream (+4 of the ios) is flushed (0x299680) when the buffer's get
// area is empty. With delim -1 it is 0x29B580(sb, n) streambuf::ignore, its result the gcount. Otherwise up to n
// bytes are taken (0x29EEF8 sbumpc), counted, stopping after delim; running out sets eofbit and failbit (3).
// Returns is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297BA0, IstreamIgnore297BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64);
    int32_t n = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t delim = arg(ctx, 2);
    g.st32(is + 4u, 0);
    const uint32_t ios = g.ld32(is);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        setReg64(ctx, 2, is64);
        return retVoid(ctx);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie); // the game's a1 from here on
    if (tie != 0)
    {
        const uint32_t buf = g.ld32(ios);
        if (g.ld32(buf + 8u) == g.ld32(buf + 4u))
            call(rdram, ctx, runtime, 0x299680u, {tie, tie});
    }
    const uint32_t sb = g.ld32(g.ld32(is));
    if (delim == 0xFFFFFFFFu)
    {
        g.st32(is + 4u, call(rdram, ctx, runtime, 0x29B580u, {sb, static_cast<uint32_t>(n)}));
        setReg64(ctx, 2, is64);
        return retVoid(ctx);
    }
    while (--n >= 0)
    {
        const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        if (c == 0xFFFFFFFFu)
        {
            const uint32_t at = g.ld32(is);
            g.st8(at + 0x1Au, static_cast<uint8_t>(g.ld8(at + 0x1Au) | 3u));
            break;
        }
        g.st32(is + 4u, g.ld32(is + 4u) + 1u);
        if (c == delim)
            break;
    }
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
