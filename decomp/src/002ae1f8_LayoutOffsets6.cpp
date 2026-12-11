// 0x2AE1F8 LayoutOffsets6(heap, out, desc): with n = desc->+0x3C + 1, lays out six parts one after another from
// heap->+8 (each start rounded up to 16): out+0x10 = start, +0x14 after n words, +0x18 after n 12-byte, +0x1C
// after n 16-byte, +0x20 after n 32-byte records, +0x24 after n words; heap->+8 = the end after desc->+8 halfwords.
// Returns out->+0x14.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AE1F8, LayoutOffsets6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), out = arg(ctx, 1), desc = arg(ctx, 2);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t start = up16(g.ld32(heap + 8));
    const uint32_t n = g.ld32(desc + 0x3C) + 1;
    const uint32_t h = g.ld32(desc + 8);
    const uint32_t p1 = up16(up16(start + (n << 2))); // rounded twice, as the original
    g.st32(out + 0x10, start);
    g.st32(out + 0x14, p1);
    const uint32_t p2 = up16(up16(n * 0xCu + p1));
    g.st32(out + 0x18, p2);
    const uint32_t p3 = up16(up16(p2 + (n << 4)));
    g.st32(out + 0x1C, p3);
    const uint32_t p4 = up16(up16(p3 + (n << 5)));
    g.st32(out + 0x20, p4);
    const uint32_t p5 = up16(up16(p4 + (n << 2)));
    g.st32(out + 0x24, p5);
    g.st32(heap + 8, up16(p5 + (h << 1)));
    ret(ctx, p1);
}
