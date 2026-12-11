// 0x2C0880 LayoutSolverArrays_2C0880(arena, upload, layout, &base, n, m, k, j): the bigger sibling of
// LayoutSolverBuffers_2C0430: carves 29 arrays for n rows, m bodies, k blocks and j joints out of the arena
// (cursor +8, start rounded up to 16 into *base). Sizes, each rounded up to 16: 4n (14 times, two spare), 32m
// twice, 64k, 4k twice, 16 x (n / 4) twice, 4j six times, 48m twice, 64n, 4 x (n / 3) and 8k (signed divisions
// toward zero). The first seven go to the upload header (+0x30, +0x48, +0x3C, +0xC, +0, +0x54, +0x60), the rest to
// the layout; a part that would end past the size gets 0 and the next one tries the same offset. *base is read
// again for the layout's +0x10 and +0x7C runs. Both get their counts (n, m, k, j, n / 3; the header +0x18 / +0x24
// = 0x11004000 and n rounded up), and the sizes 4n x 10 and 8k stay on the stack as the game leaves them. v0 is
// left at 3.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0880, LayoutSolverArrays_2C0880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), upload = arg(ctx, 1), layout = arg(ctx, 2), baseAt = arg(ctx, 3);
    const int32_t n = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t m = arg(ctx, 5), k = arg(ctx, 6), j = arg(ctx, 7);
    const Frame frame(ctx, 0xC0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto align16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t rows4 = align16(static_cast<uint32_t>(n) * 4);
    g.st32(at(0), m);
    for (uint32_t o = 4; o <= 0x28; o += 4)
        g.st32(at(o), rows4);
    const uint32_t bodies32 = align16(m * 32), blocks64 = align16(k * 64), blocks4 = align16(k * 4);
    const uint32_t quarter16 = static_cast<uint32_t>(n / 4) * 16, joints4 = align16(j * 4);
    const uint32_t bodies48 = align16(m * 48), rows64 = align16(static_cast<uint32_t>(n) * 64);
    const uint32_t blocks8 = align16(k * 8), third4 = align16(static_cast<uint32_t>(n / 3) * 4);
    g.st32(at(0x2C), blocks8);
    const uint32_t size = 14 * rows4 + 2 * bodies32 + blocks64 + 2 * blocks4 + 2 * quarter16 + 6 * joints4 +
                          2 * bodies48 + rows64 + third4 + blocks8;
    const uint32_t base = align16(g.ld32(arena + 8));
    g.st32(baseAt, base);
    g.st32(upload + 0x24, 0x11004000u);
    g.st32(upload + 0x18, 0x11004000u);
    g.st32(arena + 8, align16(base + size));
    // the parts, in order; one that does not fit gets 0
    uint32_t used = 0;
    auto part = [&](uint32_t from, uint32_t bytes) -> uint32_t {
        if (static_cast<int32_t>(size) < static_cast<int32_t>(used + bytes))
            return 0;
        const uint32_t p = from + used;
        used += bytes;
        return p;
    };
    g.st32(upload + 0x30, part(base, bodies32));
    g.st32(upload + 0x48, part(base, blocks64));
    g.st32(upload + 0x3C, part(base, blocks4));
    g.st32(upload + 0x0C, part(base, quarter16));
    g.st32(upload + 0x00, part(base, quarter16));
    g.st32(upload + 0x54, part(base, joints4));
    g.st32(upload + 0x60, part(base, joints4));
    const uint32_t n16 = align16(static_cast<uint32_t>(n));
    for (uint32_t o : {0x64u, 0x28u, 0x1Cu, 0x34u, 0x4Cu, 0x40u, 0x10u, 0x04u, 0x58u})
        g.st32(upload + o, 0);
    for (uint32_t o : {0x08u, 0x2Cu, 0x20u, 0x14u})
        g.st32(upload + o, n16);
    g.st32(upload + 0x38, m);
    g.st32(upload + 0x50, k);
    g.st32(upload + 0x44, k);
    g.st32(upload + 0x5C, j);
    g.st32(upload + 0x68, j);
    g.st32(layout + 0x118, part(base, bodies48));
    g.st32(layout + 0x10C, part(base, bodies32));
    g.st32(layout + 0x000, part(base, rows64));
    const uint32_t base2 = g.ld32(baseAt);
    for (uint32_t o : {0x10u, 0x1Cu, 0x28u, 0x34u, 0x40u, 0x4Cu, 0x58u, 0x88u, 0x64u, 0x70u})
        g.st32(layout + o, part(base2, rows4));
    const uint32_t base3 = g.ld32(baseAt);
    g.st32(layout + 0x7C, part(base3, rows4));
    g.st32(layout + 0x94, part(base3, rows4));
    g.st32(layout + 0xA0, part(base3, third4));
    g.st32(layout + 0xAC, part(base3, blocks8));
    g.st32(layout + 0xB8, part(base3, blocks4));
    for (uint32_t o : {0xC4u, 0xD0u, 0xDCu, 0xE8u})
        g.st32(layout + o, part(base3, joints4));
    // the counts
    for (uint32_t o : {0x0Cu, 0x18u, 0x24u, 0x30u, 0x3Cu, 0x48u, 0x54u, 0x60u, 0x90u, 0x6Cu, 0x78u, 0x84u, 0x9Cu})
        g.st32(layout + o, static_cast<uint32_t>(n));
    g.st32(layout + 0x114, m);
    g.st32(layout + 0x120, m);
    for (uint32_t o : {0xF0u, 0xCCu, 0xD8u, 0xE4u})
        g.st32(layout + o, j);
    g.st32(layout + 0xC0, k);
    g.st32(layout + 0xB4, k);
    g.st32(layout + 0xA8, static_cast<uint32_t>(n / 3));
    ret(ctx, 3);
}
