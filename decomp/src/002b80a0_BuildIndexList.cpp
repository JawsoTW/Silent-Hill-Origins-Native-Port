// 0x2B80A0 BuildIndexList(heap, n, m): takes a block of 0x10 + (n + 2m) * 8 bytes from the bump pointer heap->+8:
// header {n +0, m +4, entries +8, (u16) n +0xC}; entries i < n get {i, i} (two u16), then entries n .. n + 2m - 2 get
// next = i + 1 at +2, and the last one 0xFFFF (a free chain). Returns the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B80A0, BuildIndexList, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), n = arg(ctx, 1), m = arg(ctx, 2);
    const uint32_t blk = g.ld32(heap + 8);
    g.st32(blk + 8, blk + 0x10);
    g.st32(heap + 8, blk + (n + m * 2) * 8 + 0x10);
    g.st32(blk, n);
    g.st32(blk + 4, m);
    const uint32_t items = blk + 0x10;
    auto pair = [&](uint32_t i)
    {
        g.st16(items + i * 8, static_cast<uint16_t>(i));
        g.st16(items + i * 8 + 2, static_cast<uint16_t>(i));
    };
    if (n != 0)
    {
        // (unrolled by 4 in the original; a negative n runs on as the original does)
        const uint32_t first = static_cast<int32_t>(n) <= 0 ? 1u : (n & 3u);
        uint32_t i = 0;
        for (; i < first; ++i)
            pair(i);
        if (first == 0 || i < n)
            do
            {
                for (int k = 0; k < 4; ++k)
                    pair(i + k);
                i += 4;
            } while (i < n);
    }
    const uint32_t end = n + m * 2 - 1;
    uint32_t i = n;
    if (n < end)
    {
        const uint32_t e = g.ld32(blk + 8);
        do
        {
            g.st16(e + i * 8 + 2, static_cast<uint16_t>(i + 1));
            ++i;
        } while (i < end);
    }
    g.st16(g.ld32(blk + 8) + i * 8 + 2, 0xFFFF);
    g.st16(blk + 0xC, static_cast<uint16_t>(n));
    ret(ctx, blk);
}
