// 0x2FA278 MpegSetFieldPairInfo (dec, pic1, pic2) (libmpeg): like MpegSetPictureInfo for a pair of field pictures (the first field
// is pic1 when dec +0x184 = 2, which also marks the flags with 0x40, else pic2): mp (dec +0x868) +0x10 gets the first
// field's time (its own +0x18, or the clock +0x98 plus 0x1F9390(+0x90, rate +0xA0) / 2 rounded; a pending +0x100 when
// +0x108 = 2), +0x18 / +0x20 its +0x20 and packed flags; the rate becomes 1 and +0x28 / +0x30 / +0x38 get the same for
// the second field (the clock plus +0x90 / 2); header words go to the decoder; a pic1 that does not fit is reported
// (0x323AA8 message 0x6B06D8, 0x2FDD70); a whole pair (+0x28 = 1 on both) is output with pic1's +0x10 doubled
// (0x2FA9A8 with +0xC4, else 0x2F9D28), the decoder state +8 becomes 2 (+0xC0 = +0x128) and +0x834 = 1
#include "decomp_d.h"

PS2X_DECOMP(0x2FA278, MpegSetFieldPairInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1B0);
    const uint32_t dec = arg(ctx, 0), pic1 = arg(ctx, 1), pic2 = arg(ctx, 2);
    uint32_t fieldFlag = 0;
    uint32_t first, second;
    if (g.ld32(dec + 0x184) == 2)
    {
        fieldFlag = 0x40;
        first = pic1;
        second = pic2;
    }
    else
    {
        first = pic2;
        second = pic1;
    }
    g.st32(frame.at(0x100), fieldFlag);
    uint32_t mp = g.ld32(dec + 0x868);
    const uint32_t timeAt = mp + 0x10, infoAt = mp + 0x18, flagsAt = mp + 0x20;
    uint32_t clockOn = g.ld32(dec + 0x8C);
    // the first field's time
    if (clockOn == 0)
        g.st64(timeAt, g.ld64(first + 0x18));
    else
    {
        const uint64_t own = g.ld64(first + 0x18);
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
            setReg(ctx, 9, clockOn);
            jal(rdram, ctx, runtime, 0x1F9390u);
            const uint32_t half = static_cast<uint32_t>(reg64(ctx, 2) >> 1);
            g.st64(mp + 0x10, sext(g.ld32(dec + 0x98) + half + round));
            const bool oddHalf = (odd & g.ld64(dec + 0x90)) != 0;
            mp = g.ld32(dec + 0x868);
            if (oddHalf)
                g.st32(dec + 0x9C, g.ld32(dec + 0x9C) + 1);
            clockOn = g.ld32(dec + 0x8C);
        }
    }
    auto pending = [&](uint32_t at) {
        if (g.ld32(dec + 0x108) != 2)
            return;
        const uint64_t time = g.ld64(dec + 0x100);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(time)) >= 0)
        {
            g.st64(at, time);
            g.st32(dec + 0x108, 0);
            g.st64(dec + 0x100, ~0ull);
        }
    };
    auto word = [&](uint32_t pic, uint32_t off) { return sext(g.ld32(pic + off)); };
    auto packFlags = [&](uint32_t pic) {
        return (word(pic, 0x34) << 8) | word(pic, 0x2C) | (word(pic, 0x40) << 5) | (word(pic, 0x3C) << 6) |
               (word(pic, 0x38) << 7) | (word(pic, 0x30) << 3);
    };
    pending(timeAt);
    g.st64(infoAt, g.ld64(first + 0x20));
    g.st64(flagsAt, packFlags(first));
    const uint32_t mp2 = mp; // the second field's slots: +0x28 time, +0x30 info, +0x38 flags
    const int32_t firstTime = static_cast<int32_t>(g.ld32(mp2 + 0x10));
    g.st64(dec + 0xA0, 1);
    g.st32(dec + 0x98, static_cast<uint32_t>(firstTime));
    // the second field's time
    if (clockOn == 0)
        g.st64(mp2 + 0x28, g.ld64(second + 0x18));
    else
    {
        const uint64_t own = g.ld64(second + 0x18);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(own)) >= 0 || firstTime < 0)
            g.st64(mp2 + 0x28, own);
        else
        {
            const uint64_t frames = g.ld64(dec + 0x90);
            const uint32_t round = g.ld32(dec + 0x9C) & 1 & static_cast<uint32_t>(frames);
            const uint32_t half = static_cast<uint32_t>(frames >> 1);
            g.st64(mp + 0x28, sext(static_cast<uint32_t>(firstTime) + round + half));
            const bool oddHalf = (g.ld64(dec + 0x90) & 1) != 0;
            mp = g.ld32(dec + 0x868);
            if (oddHalf)
                g.st32(dec + 0x9C, g.ld32(dec + 0x9C) + 1);
        }
    }
    pending(mp2 + 0x28);
    const uint64_t secondFlags = packFlags(second);
    g.st64(mp2 + 0x30, g.ld64(second + 0x20));
    g.st64(mp2 + 0x38, secondFlags);
    const uint32_t limit = g.ld32(dec + 0xF4);
    g.st64(dec + 0xA0, 1);
    g.st32(dec + 0x98, g.ld32(mp + 0x28));
    // both fields' flags get the field mark
    const uint64_t mark = sext(g.ld32(frame.at(0x100)));
    const uint64_t flags1 = g.ld64(mp + 0x20) | mark;
    const uint64_t flags2 = g.ld64(mp + 0x38);
    g.st32(dec + 0xE0, g.ld32(first + 0x5C));
    g.st64(mp + 0x20, flags1);
    g.st64(mp + 0x38, flags2 | mark);
    g.st32(dec + 0xE4, g.ld32(first + 0x60));
    g.st32(dec + 0xC8, g.ld32(first + 0x44));
    g.st32(dec + 0xCC, g.ld32(second + 0x48));
    g.st32(dec + 0xD4, g.ld32(first + 0x50));
    g.st32(dec + 0xD8, g.ld32(second + 0x54));
    // registers the packing leaves for the calls below
    setReg64(ctx, 6, (word(second, 0x40) << 5) | (word(second, 0x3C) << 6));
    setReg(ctx, 7, g.ld32(second + 0x2C));
    setReg(ctx, 8, g.ld32(frame.at(0x100)));
    setReg(ctx, 9, 1);
    setReg(ctx, 10, mp2 + 0x28);
    setReg(ctx, 11, mp2 + 0x30);
    bool fits;
    if (limit != 0)
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF0)) < static_cast<int32_t>(g.ld32(pic1 + 4))) &&
               !(static_cast<int32_t>(limit) < static_cast<int32_t>(g.ld32(pic1 + 8)));
    else
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF8)) < static_cast<int32_t>(g.ld32(pic1 + 0xC) * g.ld32(pic1 + 0x10)));
    if (!fits)
    {
        setReg(ctx, 8, g.ld32(pic1 + 8));
        jal(rdram, ctx, runtime, 0x323AA8u, {frame.at(0), 0x100, 0x6B06D8u, g.ld32(pic1 + 4)});
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, frame.at(0)});
        retVoid(ctx);
        return;
    }
    if (g.ld32(pic1 + 0x28) != 1)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(pic2 + 0x28) != 1)
    {
        ret(ctx, g.ld32(pic2 + 0x28));
        return;
    }
    g.st32(pic1 + 0x10, g.ld32(pic1 + 0x10) << 1); // a frame of two fields: twice the height
    if (g.ld32(dec + 0xC4) != 0)
        jal(rdram, ctx, runtime, 0x2FA9A8u, {dec, pic1});
    else
        jal(rdram, ctx, runtime, 0x2F9D28u, {dec, pic1});
    g.st32(pic1 + 0x10, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(pic1 + 0x10)) >> 1));
    if (g.ld32(dec + 8) != 2)
    {
        const uint32_t next = g.ld32(dec + 0x128);
        g.st32(dec + 8, 2);
        g.st32(dec + 0xC0, next);
    }
    g.st32(dec + 0x834, 1);
    ret(ctx, 1);
}
