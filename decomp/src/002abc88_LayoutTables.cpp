// 0x2ABC88 LayoutTables(heap, n): sets up a table header for n entries at heap->+8 (rounded up to 16) and its arrays
// after it (each start rounded up to 16): +0 after the header (+0x73 rounded down, then up), then n*64, n*32, n*16,
// n*32 bytes (+8, +0x10, +0x40, +0x50 ...), the counts at +0x38/+0x3C/+0x60 = n, the list heads (+4, +0xC, +0x14,
// +0x1C, +0x24, +0x2C, +0x34, +0x44, +0x4C, +0x54) = header + 0x58, +0x5C = 0; heap->+8 = the end. Returns the
// header. Stores in the original's order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2ABC88, LayoutTables, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), n = arg(ctx, 1);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t h = up16(g.ld32(heap + 8));
    const uint32_t n64 = n << 6, n32 = n << 5, n30 = n * 0x30u, n4 = n << 2, n16 = n << 4;
    const uint32_t p0 = up16((h + 0x73) & ~0xFu); // (0x73 masked, then rounded up)
    const uint32_t head = h + 0x58;
    g.st32(h + 0x60, n);
    g.st32(h + 0x38, n);
    g.st32(h + 0x3C, n);
    const uint32_t p1 = up16(up16(p0 + n64));
    g.st32(h + 0x1C, head);
    const uint32_t p2 = up16(up16(p1 + n32));
    g.st32(h + 0, p0);
    g.st32(h + 4, head);
    g.st32(h + 8, p1);
    g.st32(h + 0xC, head);
    g.st32(h + 0x14, head);
    const uint32_t p3 = up16(up16(p2 + n16));
    g.st32(h + 0x10, p2);
    g.st32(h + 0x44, head);
    g.st32(h + 0x54, head);
    g.st32(h + 0x34, head);
    g.st32(h + 0x4C, head);
    const uint32_t p4 = up16(up16(p3 + n32));
    g.st32(h + 0x40, p3);
    g.st32(h + 0x24, head);
    g.st32(h + 0x2C, head);
    g.st32(h + 0x5C, 0);
    const uint32_t p5 = up16(up16(p4 + n16));
    g.st32(h + 0x50, p4);
    const uint32_t p6 = up16(up16(p5 + n32));
    g.st32(h + 0x30, p5);
    const uint32_t p7 = up16(up16(p6 + n32));
    g.st32(h + 0x48, p6);
    const uint32_t p8 = up16(up16(p7 + n30));
    g.st32(h + 0x20, p7);
    const uint32_t p9 = up16(p8 + n30);
    g.st32(h + 0x28, p8);
    const uint32_t p10 = p9 + n4;
    g.st32(h + 0x18, p9);
    g.st32(h + 0x58, p10);
    g.st32(heap + 8, p10 + n4);
    ret(ctx, h);
}
