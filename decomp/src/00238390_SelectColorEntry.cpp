// 0x238390 SelectColorEntry(i): makes i (-1..89) the current entry (word at 0x6B3F18), unless the word at 0x6B3F20 is
// set or i is out of range (returns 0). For i >= 0 the 24-byte entry i of the table at 0x5C0478 (see 0x2384E0
// GetColorEntry) is copied to both halves of the current record at 0x703C90, then: with +0x24 bit 0x100 the u8s
// +0x30/+0x31 = 1, +0x1C halved (signed), +0x18 shared with the word at gp-0x7B30 (taken from it if that is set,
// else given to it), u8 +0x33 = 0; without it u8 +0x33 = 1 and +0x30/+0x31 = 2; u8 +0x32 = 0. Always then: the
// word at 0x6B3F1C = 0x500 if record +8 is 0x20, else 0x100. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238390, SelectColorEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t i = static_cast<int32_t>(arg(ctx, 0));
    bool ok = false;
    if (g.ld32(0x6B3F20u) == 0 && i < 0x5A)
        ok = !(i < -1);
    if (!ok)
        return ret(ctx, 0);
    g.st32(0x6B3F18u, static_cast<uint32_t>(i));
    const uint32_t cur = 0x703C90u;
    if (i != -1)
    {
        const uint32_t src = 0x5C0478u + static_cast<uint32_t>(i) * 0x18u;
        for (uint32_t half = 0; half < 0x30; half += 0x18) // read, then written, once per half
        {
            uint8_t buf[24];
            for (uint32_t k = 0; k < 24; ++k)
                buf[k] = g.ld8(src + k);
            for (uint32_t k = 0; k < 24; ++k)
                g.st8(cur + half + k, buf[k]);
        }
        if (g.ld32(cur + 0x24) & 0x100u)
        {
            const uint32_t half = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(cur + 0x1C)) >> 1);
            const uint32_t shared = g.ld32(reg(ctx, 28) - 0x7B30u);
            g.st8(cur + 0x31, 1);
            g.st32(cur + 0x1C, half);
            g.st8(cur + 0x30, 1);
            if (shared != 0)
                g.st32(cur + 0x18, shared);
            else
                g.st32(reg(ctx, 28) - 0x7B30u, g.ld32(cur + 0x18));
            g.st8(cur + 0x33, 0);
        }
        else
        {
            g.st8(cur + 0x33, 1);
            g.st8(cur + 0x31, 2);
            g.st8(cur + 0x30, 2);
        }
        g.st8(cur + 0x32, 0);
    }
    g.st32(0x6B3F1Cu, g.ld32(cur + 8) != 0x20 ? 0x100u : 0x500u);
    ret(ctx, 1);
}
