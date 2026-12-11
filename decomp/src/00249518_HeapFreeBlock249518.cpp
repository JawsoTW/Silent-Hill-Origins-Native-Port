// 0x249518 HeapFreeBlock249518(heap, data): gives a heap block back (the 0x20-byte header sits before data: +0 prev
// block, +4 next block, +8 size, +0xC its slot in the heap's free-slot array, 0 while in use; a slot is {+0 size,
// +4 block}). A free neighbour is merged in (the header's 0x20 bytes join the size): with both free, the next
// block's slot is dropped (0x249358) and prev swallows both; with one free, it swallows / is swallowed; with
// neither, the block gets a new slot from 0x249250 (none left: it stays out of the list).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x249518, HeapFreeBlock249518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t data = arg(ctx, 1);
    const uint32_t block = data - 0x20u;
    const uint32_t prev = g.ld32(block);
    const bool prevFree = prev != 0 && g.ld32(prev + 0xCu) != 0;
    const uint32_t next = g.ld32(block + 4u);
    const bool nextFree = next != 0 && g.ld32(next + 0xCu) != 0;
    if (prevFree)
    {
        uint32_t after, left; // left: the new neighbour pointer as first read (what v0 gives when there is none)
        if (nextFree)
        {
            // prev swallows this block and next; next's free slot goes
            setReg(ctx, 6, prev);
            call(rdram, ctx, runtime, 0x249358u, {arg(ctx, 0), g.ld32(next + 0xCu)});
            const uint32_t n = g.ld32(block + 4u), p = g.ld32(data - 0x20u);
            const uint32_t nextSize = g.ld32(n + 8u);
            g.st32(p + 8u, g.ld32(p + 8u) + 0x40u + (g.ld32(block + 8u) + nextSize));
            const uint32_t p2 = g.ld32(data - 0x20u);
            g.st32(g.ld32(p2 + 0xCu), g.ld32(p2 + 8u));
            const uint32_t n2 = g.ld32(block + 4u), p3 = g.ld32(data - 0x20u);
            left = g.ld32(n2 + 4u);
            g.st32(p3 + 4u, left);
            after = g.ld32(g.ld32(block + 4u) + 4u);
        }
        else
        {
            // prev swallows this block
            g.st32(prev + 8u, g.ld32(prev + 8u) + 0x20u + g.ld32(block + 8u));
            const uint32_t p = g.ld32(data - 0x20u);
            g.st32(g.ld32(p + 0xCu), g.ld32(p + 8u));
            const uint32_t p2 = g.ld32(data - 0x20u);
            left = g.ld32(block + 4u);
            g.st32(p2 + 4u, left);
            after = g.ld32(block + 4u);
        }
        if (after == 0)
            return ret(ctx, left);
        const uint32_t p = g.ld32(data - 0x20u);
        g.st32(after, p);
        return ret(ctx, p);
    }
    if (nextFree)
    {
        // this block swallows next and takes over its slot
        g.st32(block + 8u, g.ld32(block + 8u) + 0x20u + g.ld32(next + 8u));
        g.st32(block + 0xCu, g.ld32(next + 0xCu));
        g.st32(g.ld32(next + 0xCu) + 4u, block);
        g.st32(g.ld32(g.ld32(block + 4u) + 0xCu), g.ld32(block + 8u));
        const uint32_t after = g.ld32(g.ld32(block + 4u) + 4u);
        g.st32(block + 4u, after);
        if (after != 0)
            g.st32(after, block);
        return ret(ctx, after);
    }
    setReg(ctx, 3, 0);
    setReg(ctx, 6, prev);
    const uint32_t slot = call(rdram, ctx, runtime, 0x249250u, {arg(ctx, 0), next});
    if (slot == 0)
        return ret(ctx, 0);
    g.st32(slot + 4u, block);
    const uint32_t size = g.ld32(block + 8u);
    g.st32(slot, size);
    g.st32(block + 0xCu, slot);
    return ret(ctx, size); // v0 still holds the size the game just copied
}
