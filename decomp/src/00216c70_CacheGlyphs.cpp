// 0x216C70 CacheGlyphs(font, text): makes sure every character of text has a glyph slot. Characters are read with the
// font's step (+0x260 bytes; the high byte at +0x264 further, masked by the byte at +0x25C). Codes below 5 are control
// codes (skipped with a double step), below 0x21 need nothing; a code with no slot (table at +0x28, by code) takes one
// from the free list +0x288 (moved to the used list +0x28C; the code it had before loses its table entry) and fills its
// data (slot->+8) from the font's glyph entry for the code (+0x58, 16 bytes each, count u16 at (+0x54)->+8; none: the
// data reads from address 0). Returns 1 if every character already had a slot, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216C70, CacheGlyphs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t font = arg(ctx, 0);
    uint32_t text = arg(ctx, 1), result = 1;
    while (text != 0)
    {
        const uint32_t hi = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(text + g.ld32(font + 0x264)))) &
                            g.ld8(font + 0x25C);
        const uint32_t code = g.ld8(text) | (hi << 8);
        if (code == 0)
            break;
        if (code < 5)
        {
            const uint32_t step = g.ld32(font + 0x260);
            text += step + step;
            continue;
        }
        if (code >= 0x21)
        {
            const uint32_t table = g.ld32(font + 0x28);
            if (g.ld32(table + code * 4) == 0)
            {
                const uint32_t slot = g.ld32(font + 0x288);
                if (slot != 0)
                {
                    g.st32(table + g.ld16(slot) * 4, 0);
                    const uint32_t used = g.ld32(font + 0x28C);
                    g.st32(font + 0x288, g.ld32(g.ld32(font + 0x288) + 0x10));
                    g.st32(slot + 0x10, used);
                    g.st32(font + 0x28C, slot);
                    g.st16(slot, static_cast<uint16_t>(code));
                    g.st32(g.ld32(font + 0x28) + code * 4, g.ld32(slot + 8));
                    const uint32_t count = g.ld16(g.ld32(font + 0x54) + 8);
                    uint32_t e = g.ld32(font + 0x58), entry = 0;
                    for (uint32_t i = 0; i < count; ++i, e += 16)
                        if (g.ld16(e) == code)
                        {
                            entry = e;
                            break;
                        }
                    const uint32_t data = g.ld32(slot + 8);
                    g.st32(slot + 0xC, entry);
                    g.st16(data, static_cast<uint16_t>(code));
                    const uint32_t f0 = g.ld32(data + 8);
                    g.st8(data + 6, g.ld8(entry + 6));
                    const uint32_t f1 = g.ld32(data + 0xC);
                    g.st8(data + 7, g.ld8(entry + 7));
                    g.st32(data + 0x10, f0);
                    g.st32(data + 0x14, f1);
                    g.st16(data + 2, g.ld16(entry + 2));
                    g.st8(data + 4, g.ld8(entry + 4));
                    g.st8(data + 5, static_cast<uint8_t>(-g.ld8(entry + 5)));
                    std::memcpy(&ctx->f[0], &f0, 4);
                    std::memcpy(&ctx->f[1], &f1, 4);
                }
                result = 0;
            }
        }
        text += g.ld32(font + 0x260);
    }
    ret(ctx, result);
}
