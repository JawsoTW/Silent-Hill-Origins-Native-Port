// 0x2F9FB8 MpegSetPictureInfo (dec, pic) (libmpeg): the stream time for mp (dec +0x868) +0x10: the picture's own (+0x18) when it has one or there is
// no running clock (+0x8C, +0x98 < 0); else the clock plus frames * rate (0x1F9390(+0x90, rate +0xA0) / 2, rounded
// by the low bits; +0x9C counts the odd halves); a pending time (+0x108 = 2, +0x100) replaces it; mp +0x18 / +0x20 get
// the picture's +0x20 and its packed flags; the rate (from 0x6866A8 by the flags) and header words go to the decoder;
// a picture that does not fit (+4 / +8 against +0xF0 / +0xF4, or +0xC * +0x10 against +0xF8) is reported (0x323AA8
// message 0x6B06D8, 0x2FDD70) and nothing more done; a whole one (+0x28 = 1) is output (0x2FA9A8 with +0xC4, else
// 0x2F9D28), the decoder state +8 becomes 2 (+0xC0 = +0x128) and +0x834 = 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F9FB8, MpegSetPictureInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x190);
    const uint32_t dec = arg(ctx, 0), pic = arg(ctx, 1);
    uint32_t mp = g.ld32(dec + 0x868);
    const uint32_t timeAt = mp + 0x10, infoAt = mp + 0x18, flagsAt = mp + 0x20;
    if (g.ld32(dec + 0x8C) == 0)
        g.st64(timeAt, g.ld64(pic + 0x18));
    else
    {
        const uint64_t own = g.ld64(pic + 0x18);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(own)) >= 0 || static_cast<int32_t>(g.ld32(dec + 0x98)) < 0)
            g.st64(timeAt, own);
        else
        {
            const uint64_t rate = sext(static_cast<uint32_t>(g.ld64(dec + 0xA0)));
            const uint64_t frames = g.ld64(dec + 0x90);
            const uint32_t odd = static_cast<uint32_t>(rate) & 1;
            const uint32_t round = odd & g.ld32(dec + 0x9C) & 1 & static_cast<uint32_t>(frames);
            setReg64(ctx, 4, frames);
            setReg64(ctx, 5, rate);
            jal(rdram, ctx, runtime, 0x1F9390u);
            const uint32_t half = static_cast<uint32_t>(reg64(ctx, 2) >> 1);
            g.st64(mp + 0x10, sext(g.ld32(dec + 0x98) + half + round));
            const bool oddHalf = (odd & g.ld64(dec + 0x90)) != 0;
            mp = g.ld32(dec + 0x868);
            if (oddHalf)
                g.st32(dec + 0x9C, g.ld32(dec + 0x9C) + 1);
        }
    }
    if (g.ld32(dec + 0x108) == 2)
    {
        const uint64_t pending = g.ld64(dec + 0x100);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(pending)) >= 0)
        {
            g.st64(timeAt, pending);
            g.st32(dec + 0x108, 0);
            g.st64(dec + 0x100, ~0ull);
        }
    }
    auto word = [&](uint32_t off) { return sext(g.ld32(pic + off)); };
    const uint64_t packed = (word(0x34) << 8) | word(0x2C) | (word(0x40) << 5) | (word(0x3C) << 6) | (word(0x38) << 7) |
                            (word(0x30) << 3);
    g.st64(infoAt, g.ld64(pic + 0x20));
    g.st64(flagsAt, packed);
    const uint32_t limit = g.ld32(dec + 0xF4);
    const uint32_t rateIndex = static_cast<uint32_t>(g.ld64(mp + 0x20) >> 5) & 0xF;
    g.st32(dec + 0x98, g.ld32(mp + 0x10));
    g.st32(dec + 0xE0, g.ld32(pic + 0x5C));
    g.st64(dec + 0xA0, g.ld32(0x6866A8u + rateIndex * 4));
    g.st32(dec + 0xE4, g.ld32(pic + 0x60));
    g.st32(dec + 0xC8, g.ld32(pic + 0x44));
    g.st32(dec + 0xCC, g.ld32(pic + 0x48));
    g.st32(dec + 0xD0, g.ld32(pic + 0x4C));
    g.st32(dec + 0xD4, g.ld32(pic + 0x50));
    g.st32(dec + 0xD8, g.ld32(pic + 0x54));
    g.st32(dec + 0xDC, g.ld32(pic + 0x58));
    bool fits;
    if (limit != 0)
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF0)) < static_cast<int32_t>(g.ld32(pic + 4))) &&
               !(static_cast<int32_t>(limit) < static_cast<int32_t>(g.ld32(pic + 8)));
    else
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF8)) < static_cast<int32_t>(g.ld32(pic + 0xC) * g.ld32(pic + 0x10)));
    if (!fits)
    {
        setReg(ctx, 8, g.ld32(pic + 8));
        jal(rdram, ctx, runtime, 0x323AA8u, {frame.at(0), 0x100, 0x6B06D8u, g.ld32(pic + 4)});
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, frame.at(0)});
        retVoid(ctx);
        return;
    }
    if (g.ld32(pic + 0x28) != 1)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(dec + 0xC4) != 0)
        jal(rdram, ctx, runtime, 0x2FA9A8u, {dec, pic});
    else
        jal(rdram, ctx, runtime, 0x2F9D28u, {dec, pic});
    if (g.ld32(dec + 8) != 2)
    {
        const uint32_t next = g.ld32(dec + 0x128);
        g.st32(dec + 8, 2);
        g.st32(dec + 0xC0, next);
    }
    g.st32(dec + 0x834, 1);
    ret(ctx, 1);
}
