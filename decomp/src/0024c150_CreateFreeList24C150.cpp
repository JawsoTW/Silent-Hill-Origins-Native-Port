// 0x24C150 CreateFreeList24C150(count, size, align, blocks, header, hint) (RenderWare's RwFreeListCreate-style pool):
// takes the 0x24 byte header given (it is then marked 3) or allocates one (0x7310D0 with 0x24, or 0x7310E0 with the
// heap at gp - 0x7AC0 when that is set; marked 2; NULL returns 0). The header holds the entry count rounded up to the
// alignment (default 0x10) at +0, the entry size +4, the bitmap size in bytes ((size + 7) / 8) +8, the alignment
// +0xC and a ring of blocks at +0x10 (empty: pointing at itself). When the global at gp - 0x7AC8 is set, `blocks`
// blocks are allocated (0x730FC8 +0x108, size bitmap + count * size + 8 + align - 1, with the hint), linked at
// the ring's tail and their bitmaps cleared; one that fails frees the whole list (0x24C358) and returns 0. The
// header is put at the head of the global list of free lists (0x6B3F68, its link at +0x1C) and returned.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24C150, CreateFreeList24C150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const uint32_t kAt[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&]()
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = reg(ctx, 4), size = reg(ctx, 5), hint = reg(ctx, 9);
    const uint64_t hint64 = reg64(ctx, 9);
    uint32_t blocks = g.ld32(gp - 0x7AC8u) != 0 ? reg(ctx, 7) : 0u;
    const uint32_t align = reg(ctx, 6) != 0 ? reg(ctx, 6) : 0x10u;
    uint64_t header = reg64(ctx, 8);
    uint32_t kind;
    if (header == 0)
    {
        const uint32_t heap = g.ld32(gp - 0x7AC0u);
        if (heap != 0) // the heap's own allocator: a0 stays the heap (the game skips the size)
            call(rdram, ctx, runtime, g.ld32(0x7310E0u), {heap, hint & 0xFF0000u});
        else
            call(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x24u, hint & 0xFF0000u});
        header = reg64(ctx, 2);
        if (static_cast<uint32_t>(header) == 0)
        {
            setReg(ctx, 2, 0);
            return finish();
        }
        kind = 2;
    }
    else
        kind = 3;
    const uint32_t h = static_cast<uint32_t>(header);
    g.st32(h + 0x18u, kind);
    const uint32_t entries = (count - 1u + align) & (0u - align);
    const uint32_t bitmap = (size + 7u) >> 3;
    const uint32_t ring = h + 0x10u;
    g.st32(h + 0u, entries);
    g.st32(h + 4u, size);
    g.st32(h + 0xCu, align);
    g.st32(h + 8u, bitmap);
    g.st32(ring, ring);
    g.st32(h + 0x14u, ring);
    if (blocks != 0)
    {
        const uint32_t blockSize = bitmap + (size * entries + 8u) + align;
        do
        {
            setReg64(ctx, 5, hint64); // the whole register, as the game's daddu copy
            call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108u), {blockSize - 1u});
            const uint64_t got = reg64(ctx, 2);
            setReg64(ctx, 7, got);
            const uint32_t block = static_cast<uint32_t>(got);
            if (block == 0)
            {
                setReg64(ctx, 4, header);
                call(rdram, ctx, runtime, 0x24C358u);
                setReg(ctx, 2, 0);
                return finish();
            }
            g.st32(block + 4u, 0);
            g.st32(block + 0u, 0);
            --blocks;
            g.st32(block + 4u, ring);
            g.st32(block + 0u, g.ld32(ring));
            g.st32(g.ld32(ring) + 4u, block);
            g.st32(ring, block);
            call(rdram, ctx, runtime, 0x3124F4u, {block + 8u, 0u, bitmap});
        } while (blocks != 0);
    }
    const uint32_t lists = 0x6B3F68u;
    g.st32(h + 0x20u, lists);
    g.st32(h + 0x1Cu, g.ld32(lists));
    g.st32(g.ld32(lists) + 4u, h + 0x1Cu);
    g.st32(lists, h + 0x1Cu);
    setReg64(ctx, 2, header);
    finish();
}
