// 0x2C48B0 LayoutOffsets(desc, out, n, m, k): lays out parts one after another from desc->+8 (each start rounded up
// to 16): out[0] = start, out[1] after n 0x4C-byte records, out[2] after n words, out[3] after k 16-byte items;
// desc->+8 = the end after m more words. Returns out[2].
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C48B0, LayoutOffsets, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), out = arg(ctx, 1), n = arg(ctx, 2), m = arg(ctx, 3), k = arg(ctx, 4);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t p0 = up16(g.ld32(desc + 8));
    g.st32(out, p0);
    const uint32_t p1 = up16(up16(n * 0x4Cu + p0)); // rounded twice, as the original
    g.st32(out + 4, p1);
    const uint32_t p2 = up16(up16(p1 + (n << 2)));
    g.st32(out + 8, p2);
    const uint32_t p3 = up16(up16(p2 + (k << 4)));
    g.st32(out + 0xC, p3);
    g.st32(desc + 8, up16(p3 + (m << 2)));
    ret(ctx, p2);
}
