// 0x2988D8 IstreamExtractStreambuf2988D8(is, sb) (C++ library, istream& operator>>(streambuf*)): a stream already in
// a bad state (ios state byte +0x1A) gets failbit (2) and returns. Otherwise the tied stream (+4) is flushed
// (0x299680) and, with skipws (flags +0x10 bit 0), leading white space is skipped (0x2997B0; 0 = return). Then bytes
// move from is's buffer (0x29EEF8 sbumpc) into sb (0x29EF40) until the source ends (eofbit, 1) or sb refuses one
// (failbit). Returns is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2988D8, IstreamExtractStreambuf2988D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64), sb = arg(ctx, 1);
    const auto setState = [&](uint32_t bits) {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | bits));
        setReg(ctx, 3, ios);
    };
    uint32_t ios = g.ld32(is);
    const uint32_t state = g.ld8(ios + 0x1Au);
    bool ok;
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        ok = false;
    }
    else
    {
        if (g.ld32(ios + 4u) != 0)
        {
            call(rdram, ctx, runtime, 0x299680u, {g.ld32(ios + 4u)});
            ios = g.ld32(is);
        }
        if (g.ld64(ios + 0x10u) & 1u)
            ok = call(rdram, ctx, runtime, 0x2997B0u, {is}) != 0;
        else
            ok = true;
    }
    if (ok)
    {
        const uint32_t from = g.ld32(g.ld32(is));
        for (;;)
        {
            const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {from});
            if (c == 0xFFFFFFFFu)
            {
                setState(1);
                break;
            }
            if (call(rdram, ctx, runtime, 0x29EF40u, {c, sb}) == 0xFFFFFFFFu)
            {
                setState(2);
                break;
            }
        }
    }
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
