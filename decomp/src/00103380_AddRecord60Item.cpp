// 0x103380 AddRecord60Item(obj, i, word, half): record i (0x60 bytes each) of the array at obj+0xD8 holds n = +0x58
// items (words at +0x28, halfwords at +0x48). Returns half if an item with both (word compared as a whole register)
// is there; else appends it and returns the new n.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103380, AddRecord60Item, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t off = arg(ctx, 1) * 0x60u;
    const uint32_t half = arg(ctx, 3) & 0xFFFFu;
    const uint32_t base = g.ld32(obj + 0xD8);
    const uint32_t n = g.ld32(off + base + 0x58);
    if (n != 0)
    {
        uint32_t w = off + base + 0x28, h = off + base + 0x48;
        for (uint64_t k = 0;; w += 4, h += 2)
        {
            const uint32_t word = g.ld32(w);
            ++k;
            if (reg64(ctx, 6) == sext(word) && g.ld16(h) == half)
                return ret(ctx, half);
            if (!(k < sext(n))) // the count compared unsigned as a 64-bit register
                break;
        }
    }
    const uint32_t rec = off + g.ld32(obj + 0xD8);
    const uint32_t m = g.ld32(rec + 0x58);
    g.st32(rec + (m << 2) + 0x28, arg(ctx, 2));
    g.st16(off + g.ld32(obj + 0xD8) + (m << 1) + 0x48, static_cast<uint16_t>(half));
    const uint32_t rec2 = off + g.ld32(obj + 0xD8);
    const uint32_t m2 = g.ld32(rec2 + 0x58) + 1;
    g.st32(rec2 + 0x58, m2);
    ret(ctx, m2);
}
