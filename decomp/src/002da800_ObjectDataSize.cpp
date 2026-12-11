// 0x2DA800 ObjectDataSize(obj, flags, out): 0x28 bytes, plus (when the low 28 bits of obj->+0x40 are set) a part
// of that many bytes after an alignment of 1 << (+0x40 >> 28) (its offset, (that alignment + 0x27) rounded down to
// it, goes to *out, else *out = 0), plus 4 with flags bit 1, plus 8 + 12 * u16 +0xC + 8 * u16 +0xE of obj->+0x4C
// with flags bit 0. out = 0: the offset goes to a word on the (dead) stack instead, as the original.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DA800, ObjectDataSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t out = reg64(ctx, 6) != 0 ? arg(ctx, 2) : reg(ctx, 29) - 0x10;
    const uint32_t w = g.ld32(obj + 0x40);
    uint32_t size = 0x28;
    if ((w & 0x0FFFFFFFu) != 0)
    {
        const uint32_t align = 1u << ((w >> 28) & 31);
        const uint32_t off = (align + 0x27) & (0u - align);
        g.st32(out, off);
        size = off + (g.ld32(obj + 0x40) & 0x0FFFFFFFu);
    }
    else
        g.st32(out, 0);
    if (flags & 2)
        size += 4;
    if (flags & 1)
    {
        const uint32_t d = g.ld32(obj + 0x4C);
        size += 8;
        size += g.ld16(d + 0xC) * 0xCu;
        size += static_cast<uint32_t>(g.ld16(d + 0xE)) << 3;
    }
    ret(ctx, size);
}
