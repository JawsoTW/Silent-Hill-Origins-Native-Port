// 0x29B0C8 IstreamGetToken29B0C8(is, out, delim) (C++ library istream reader): gcount (+4) cleared through the
// result. A stream in a bad state gets failbit, *out = 0 and gcount 0. Else the tied stream (+4 of the ios) is
// flushed (0x299680) when the get area is empty, then 0x29AF88(sb, &count, delim) reads; *out = its result and
// gcount = the count it left (0 when it returned NULL). When the streambuf is at its end (flag 0x10) eofbit is set,
// and failbit too when nothing was read. Returns is.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x29B0C8, IstreamGetToken29B0C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64), out = arg(ctx, 1);
    const uint32_t delim = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 2))));
    const uint32_t ios = g.ld32(is);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        setReg(ctx, 4, 0);
        setReg(ctx, 6, delim);
        g.st32(out, 0);
        g.st32(is + 4u, 0);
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
    const uint32_t count = frame.at(0);
    st<uint64_t>(rdram, count, 0);
    const uint32_t sb = g.ld32(g.ld32(is));
    const uint32_t got = call(rdram, ctx, runtime, 0x29AF88u, {sb, count, delim});
    g.st32(out, got);
    g.st32(is + 4u, got != 0 ? g.ld32(count) : 0u);
    if ((g.ld32(sb) & 0x10u) != 0)
    {
        const uint32_t at = g.ld32(is);
        g.st8(at + 0x1Au, static_cast<uint8_t>(g.ld8(at + 0x1Au) | 1u));
        setReg(ctx, 4, g.ld32(is + 4u));
        if (g.ld32(is + 4u) == 0)
        {
            const uint32_t at2 = g.ld32(is);
            g.st8(at2 + 0x1Au, static_cast<uint8_t>(g.ld8(at2 + 0x1Au) | 2u));
        }
    }
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
