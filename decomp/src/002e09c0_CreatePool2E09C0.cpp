// 0x2E09C0 CreatePool2E09C0 (size, itemSize, align, blocks, pool, heap): sets up a block pool. Without `pool` it allocates its 0x24-byte header
// (from the allocator at gp-0x73D0 through 0x2E0600(.., 0x30800) when there is one, else 0x2DC1D8(0x24, heap)); type
// +0x18 = 2 then, 3 for a given one. +0 the size rounded up to align (0 counts as 1), +4 itemSize, +8 (itemSize + 7) / 8
// (bytes of the in-use bitmap), +0xC align, +0x10 / +0x14 an empty block ring. Then `blocks` blocks of bitmap + size *
// itemSize + 8 (+ align) bytes from 0x2DC1D8 are put on the ring and their bitmaps cleared (0x3124F4 = memset); when one
// fails the pool is destroyed (0x2E0C00) and 0 returned. Finally the pool goes onto the global list at gp-0x6FC0
#include "decomp_d.h"

PS2X_DECOMP(0x2E09C0, CreatePool2E09C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t pool = arg(ctx, 4);
    const uint32_t size = arg(ctx, 0), itemSize = arg(ctx, 1), heap = arg(ctx, 5);
    const uint32_t align = arg(ctx, 2) != 0 ? arg(ctx, 2) : 1;
    uint32_t blocks = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28);
    uint32_t type = 3;
    if (pool == 0)
    {
        const uint32_t allocator = g.ld32(gp - 0x73D0);
        if (allocator != 0)
            pool = jal(rdram, ctx, runtime, 0x2E0600u, {allocator, 0x30800u});
        else
            pool = jal(rdram, ctx, runtime, 0x2DC1D8u, {0x24, heap});
        if (pool == 0)
        {
            ret(ctx, 0);
            return;
        }
        type = 2;
    }
    g.st32(pool + 0x18, type);
    const uint32_t rounded = (size - 1 + align) & (0u - align);
    const uint32_t bitmapBytes = (itemSize + 7) >> 3;
    const uint32_t ring = pool + 0x10;
    g.st32(pool + 0, rounded);
    g.st32(pool + 4, itemSize);
    g.st32(pool + 0xC, align);
    g.st32(pool + 8, bitmapBytes);
    g.st32(pool + 0x10, ring);
    g.st32(pool + 0x14, ring);
    if (blocks != 0)
    {
        const uint32_t blockBytes = bitmapBytes + (itemSize * rounded + 8);
        do
        {
            const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {blockBytes + align, heap});
            if (block == 0)
            {
                setReg(ctx, 7, block); // a3 still holds the failed answer
                jal(rdram, ctx, runtime, 0x2E0C00u, {pool});
                ret(ctx, 0);
                return;
            }
            g.st32(block + 4, 0);
            g.st32(block + 0, 0);
            --blocks;
            // onto the ring after the head: block->prev = head, block->next = old first
            g.st32(block + 4, ring);
            g.st32(block + 0, g.ld32(pool + 0x10));
            g.st32(g.ld32(pool + 0x10) + 4, block);
            g.st32(pool + 0x10, block);
            jal(rdram, ctx, runtime, 0x3124F4u, {block + 8, 0, bitmapBytes});
        } while (blocks != 0);
    }
    // onto the global pool list
    const uint32_t list = gp - 0x6FC0;
    g.st32(pool + 0x20, list);
    g.st32(pool + 0x1C, g.ld32(list));
    g.st32(g.ld32(list) + 4, pool + 0x1C);
    g.st32(list, pool + 0x1C);
    ret(ctx, pool);
}
