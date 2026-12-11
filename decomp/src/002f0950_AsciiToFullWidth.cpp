// 0x2F0950 AsciiToFullWidth (out, text): clears 64 bytes at out, then writes each character of text as a two-byte
// (big-endian) full-width code. Punctuation ranges use the halfword table at 0x6B0008; digits, capitals and small
// letters use the (base, sub) pairs at 0x6AFFF8: code = base + c - sub. Any other character reuses the pair of the
// last digit / letter class seen (digits at the start). Returns 0 (the final terminator byte)
#include "decomp_d.h"

PS2X_DECOMP(0x2F0950, AsciiToFullWidth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kPunct = 0x6B0008, kClass = 0x6AFFF8;
    uint32_t out = arg(ctx, 0), text = arg(ctx, 1);
    for (uint32_t i = 0; i < 64; ++i)
        g.st8(out + i, 0);
    uint32_t cls = 0x30; // as in the game: an odd start value, so a leading symbol reads past the table
    while (g.ld8(text) != 0)
    {
        const int32_t c = static_cast<int8_t>(g.ld8(text));
        ++text;
        uint32_t punct = 0; // 0 means "not punctuation"; otherwise table index = c - (punct + 0x1F)
        const uint32_t u = static_cast<uint32_t>(c);
        if (u - 0x20 < 0x10)      punct = 0x01; // space .. '/'
        else if (u - 0x30 < 10)   cls = 0;      // digits
        else if (u - 0x3A < 7)    punct = 0x0B; // ':' .. '@'
        else if (u - 0x41 < 26)   cls = 1;      // capitals
        else if (u - 0x5B < 6)    punct = 0x25; // '[' .. '`'
        else if (u - 0x61 < 26)   cls = 2;      // small letters
        else if (u - 0x7B < 4)    punct = 0x3F; // '{' .. '~'
        uint32_t code;
        if (punct != 0)
            code = g.ld16(kPunct + (u - (punct + 0x1F)) * 2);
        else
            code = g.ld16(kClass + cls * 4) + u - g.ld16(kClass + cls * 4 + 2);
        g.st8(out, static_cast<uint8_t>(code >> 8));
        g.st8(out + 1, static_cast<uint8_t>(code));
        out += 2;
    }
    ret(ctx, 0);
}
