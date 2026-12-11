// 0x206C30 Utf16ToUtf8(text, out): converts a 0-ended 16-bit string to UTF-8 (1, 2 or 3 bytes per character;
// characters below 10 are dropped) into out, or, when out is 0, into a new block of the right size (0x202220(size)).
// Returns the output (0 for no text).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206C30, Utf16ToUtf8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t text = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x20);

    if (text == 0)
        return ret(ctx, 0);
    if (out == 0)
    {
        uint32_t size = 0;
        for (uint32_t at = text; g.ld16(at) != 0; at += 2)
        {
            const uint32_t c = g.ld16(at);
            if (c < 10)
                continue;
            size += c < 0x80 ? 1u : c < 0x800 ? 2u : 3u;
        }
        out = call(rdram, ctx, runtime, 0x202220u, {size + 1u});
    }
    uint32_t to = out;
    for (; g.ld16(text) != 0; text += 2)
    {
        const uint32_t c = g.ld16(text);
        if (c < 10)
            continue;
        if (c >= 0x80)
        {
            if (c >= 0x800)
            {
                g.st8(to++, static_cast<uint8_t>(c >> 12 | 0xE0u));
                g.st8(to++, static_cast<uint8_t>((g.ld16(text) >> 6 & 0x3Fu) | 0x80u));
            }
            else
                g.st8(to++, static_cast<uint8_t>(c >> 6 | 0xC0u));
            g.st8(to++, static_cast<uint8_t>((g.ld8(text) & 0x3Fu) | 0x80u));
        }
        else
            g.st8(to++, g.ld8(text));
    }
    g.st8(to, 0);
    ret(ctx, out);
}
