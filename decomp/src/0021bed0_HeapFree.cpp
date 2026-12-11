// 0x21BED0 HeapFree(heap, block, size): puts block (size rounded down to 16) back on heap's address-ordered free list
// (heap->+0xC: next +0, size +4), merging it with the free blocks right before and after it. Returns the size of the
// free block it ends up in, or -1 for a size under 16. (Freeing the list's first block again reads address 4 and
// writes address 0, as the original does.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21BED0, HeapFree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), block = arg(ctx, 1);
    const uint32_t size = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 2)) / 16) * 16;
    if (static_cast<int32_t>(size) <= 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t total = size, b = block;
    g.st32(block, 0);
    g.st32(block + 4, size);
    const uint32_t head = g.ld32(heap + 0xC);
    if (head == 0 || block < head)
    {
        g.st32(block, head);
        g.st32(heap + 0xC, block);
    }
    else
    {
        uint32_t prev = 0, next = head;
        if (head < block)
        {
            prev = head;
            while ((next = g.ld32(prev)) != 0 && next < block)
                prev = next;
        }
        const uint32_t prevSize = g.ld32(prev + 4);
        if (prev + prevSize == block)
        {
            g.st32(prev + 4, prevSize + size);
            total += prevSize;
            b = prev;
        }
        else
        {
            g.st32(block, next);
            g.st32(prev, block);
        }
    }
    const uint32_t bs = g.ld32(b + 4), after = g.ld32(b);
    if (b + bs == after)
    {
        const uint32_t as = g.ld32(after + 4);
        total += as;
        g.st32(b + 4, bs + as);
        g.st32(b, g.ld32(after));
    }
    ret(ctx, total);
}
