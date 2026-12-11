// 0x2C0430 LayoutSolverBuffers_2C0430(arena, upload, layout, &base, n, m, k): carves the solver's work arrays
// for n rows, m bodies and k blocks out of the arena (cursor +8). The block starts at the cursor rounded up to 16
// (stored at *base), and the cursor moves past the whole size: 192 x (n / 4) bytes, then 8 x (n / 4) four times,
// 4m four times, 4k, 16 x (n / 4) five times and 64 x (n / 3) twice, each rounded up to 16 (signed divisions
// toward zero). Twelve of those parts are handed out in order to the layout's fields (+0, +0x1C, +0x28, +0x34,
// +0x10, +0x40, +4, +0x4C, +0x70, +0x64, +0x88, +0x94); a part that would end past the size gets 0 and the next
// one tries the same offset. The last two use *base read again. The layout's counts get n, m, k, n / 4 and 2 x (n
// / 4) rounded up to 16, and the upload header (+0 = 0x11004550, +0xC = 0x11004AA0, +8 and +0x14 = n rounded up).
// v0 is left at -16.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0430, LayoutSolverBuffers_2C0430, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), upload = arg(ctx, 1), layout = arg(ctx, 2), baseAt = arg(ctx, 3);
    const int32_t n = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t m = arg(ctx, 5), k = arg(ctx, 6);
    auto align16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t quarter = static_cast<uint32_t>(n / 4), third = static_cast<uint32_t>(n / 3);
    const uint32_t rowsSize = quarter * 2 * 0x60;
    const uint32_t quarter8 = align16(quarter * 8), bodies4 = align16(m * 4), blocks4 = align16(k * 4);
    const uint32_t quarter16 = quarter * 16, third64 = align16(third * 64);
    const uint32_t size = rowsSize + 4 * quarter8 + 4 * bodies4 + blocks4 + 2 * quarter16 + 3 * align16(quarter16) +
                          2 * third64;
    const uint32_t base = align16(g.ld32(arena + 8));
    g.st32(baseAt, base);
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
    g.st32(layout + 0x00, part(base, rowsSize));
    g.st32(layout + 0x1C, part(base, quarter8));
    g.st32(layout + 0x28, part(base, quarter8));
    g.st32(layout + 0x34, part(base, bodies4));
    g.st32(layout + 0x10, part(base, bodies4));
    g.st32(layout + 0x40, part(base, bodies4));
    g.st32(layout + 0x04, part(base, bodies4));
    g.st32(layout + 0x4C, part(base, blocks4));
    g.st32(layout + 0x70, part(base, quarter8));
    g.st32(layout + 0x64, part(base, quarter8));
    const uint32_t base2 = g.ld32(baseAt);
    g.st32(layout + 0x88, part(base2, quarter16));
    const uint32_t last = part(base2, quarter16);
    // the counts
    const uint32_t n16 = align16(static_cast<uint32_t>(n)), m16 = align16(m), k16 = align16(k);
    const uint32_t quarter16s = align16(quarter), half16 = align16(quarter * 2);
    g.st32(layout + 0x94, last);
    g.st32(layout + 0x30, half16);
    g.st32(layout + 0x0C, m16);
    g.st32(layout + 0x54, k16);
    g.st32(layout + 0x6C, quarter16s);
    g.st32(layout + 0x9C, n16);
    g.st32(layout + 0x24, half16);
    g.st32(layout + 0x3C, m16);
    g.st32(layout + 0x18, m16);
    g.st32(layout + 0x48, m16);
    g.st32(layout + 0x78, quarter16s);
    g.st32(layout + 0x90, n16);
    g.st32(upload + 0x14, n16);
    g.st32(upload + 0x00, 0x11004550u);
    g.st32(upload + 0x0C, 0x11004AA0u);
    g.st32(upload + 0x08, n16);
    ret(ctx, 0xFFFFFFF0u);
}
