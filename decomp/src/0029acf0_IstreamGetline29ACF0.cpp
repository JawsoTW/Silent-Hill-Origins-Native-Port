// 0x29ACF0 IstreamGetline29ACF0(is, buf, n, delim) (C++ library, istream::getline): gcount (+4) = 0; n <= 0 or a
// stream in a bad state sets failbit. Else (the tied stream flushed by 0x299680 when the get area is empty) up to n-1
// characters are read by 0x29E670(sb, buf, n-1, delim, -1, &last), gcount = what it returns. When it stopped on a
// character, the next one is taken (0x29EEF8); not the delimiter, it is put back (0x29B898) with failbit. At the end
// eofbit is set (and failbit when nothing was read). buf is ended with a 0 and the delimiter counted in gcount.
// Returns is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29ACF0, IstreamGetline29ACF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    for (int i = 0; i < 5; ++i) // s0 at +0x10 up to s4 at +0x50 (sd)
        st<uint64_t>(rdram, frame.at(0x10u + 0x10u * i), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64), buf = arg(ctx, 1), last = frame.at(0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t delim = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 3))));
    const uint32_t delimByte = delim & 0xFFu;
    const auto setState = [&](uint32_t bits) {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | bits));
    };
    g.st32(is + 4u, 0);
    if (n <= 0)
    {
        setState(2);
        setReg64(ctx, 2, is64);
        return retVoid(ctx);
    }
    const uint32_t ios = g.ld32(is);
    uint32_t lastChar;
    if (g.ld8(ios + 0x1Au) != 0)
    {
        setState(2);
        setReg(ctx, 6, static_cast<uint32_t>(n - 1));
        g.st32(last, 0xFFFFFFFFu);
        lastChar = 0xFFFFFFFFu;
    }
    else
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 5, tie);
        if (tie != 0)
        {
            const uint32_t area = g.ld32(ios);
            if (g.ld32(area + 8u) == g.ld32(area + 4u))
                call(rdram, ctx, runtime, 0x299680u, {tie, tie});
        }
        const uint32_t sb = g.ld32(g.ld32(is));
        g.st32(is + 4u, call(rdram, ctx, runtime, 0x29E670u,
                             {sb, buf, static_cast<uint32_t>(n - 1), delim, 0xFFFFFFFFu, last}));
        bool atEnd = g.ld32(last) == 0xFFFFFFFFu;
        if (!atEnd)
        {
            const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {sb});
            g.st32(last, c);
            if (c == 0xFFFFFFFFu)
                atEnd = true;
            else if (c != delimByte)
            {
                setState(2);
                call(rdram, ctx, runtime, 0x29B898u, {sb});
            }
        }
        if (atEnd)
        {
            const uint32_t gcount = g.ld32(is + 4u);
            setReg(ctx, 4, 3);
            setReg(ctx, 5, gcount);
            setReg(ctx, 6, g.ld32(is));
            setState(gcount == 0 ? 3u : 1u);
        }
        lastChar = g.ld32(last);
    }
    g.st8(buf + g.ld32(is + 4u), 0);
    if (lastChar == delimByte)
        g.st32(is + 4u, g.ld32(is + 4u) + 1u);
    setReg(ctx, 3, lastChar);
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
