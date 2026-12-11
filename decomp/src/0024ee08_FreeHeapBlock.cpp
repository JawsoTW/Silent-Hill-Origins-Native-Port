// 0x24EE08 FreeHeapBlock(data): frees the heap block whose data is at data (header 0x20 bytes before: heap +0,
// next +4, prev +8, size +0xC, used flag bit 0 of +0x10). Marks it free, makes it the heap's first free block
// (heap +4) when there is none or it comes before, then merges it with a free previous block and then with a free
// next block (each merge adds the other's size plus the 0x20 header). v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24EE08, FreeHeapBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t block = arg(ctx, 0) - 0x20;
    g.st32(block + 0x10, 0);
    const uint32_t prev = g.ld32(block + 8);
    const uint32_t heap = g.ld32(block);
    const uint32_t next = g.ld32(block + 4);
    uint32_t v0 = g.ld32(heap + 4);
    if (v0 == 0)
        g.st32(heap + 4, block);
    else
    {
        v0 = block < v0 ? 1 : 0;
        if (v0 != 0)
            g.st32(heap + 4, block);
    }
    if (prev != 0)
    {
        v0 = ~g.ld32(prev + 0x10) & 1;
        if (v0 != 0)
        {
            g.st32(prev + 4, next);
            if (next != 0)
                g.st32(next + 8, prev);
            v0 = g.ld32(prev + 0xC) + 0x20 + g.ld32(block + 0xC);
            g.st32(prev + 0xC, v0);
            block = prev;
        }
    }
    if (next != 0)
    {
        v0 = ~g.ld32(next + 0x10) & 1;
        if (v0 != 0)
        {
            g.st32(block + 4, g.ld32(next + 4));
            v0 = g.ld32(next + 4);
            if (v0 != 0)
                g.st32(v0 + 8, block);
            v0 = g.ld32(block + 0xC) + 0x20 + g.ld32(next + 0xC);
            g.st32(block + 0xC, v0);
        }
    }
    ret(ctx, v0);
}
