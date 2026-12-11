// 0x1095F0 ChunkAlloc_1095F0(size, &count): the node allocator's chunk_alloc (the SGI STL kind): hands out
// size x *count bytes from the free area 0x3382D0..0x3382D4, or as many whole nodes as fit (*count lowered), else
// puts the leftover on its free list (16 lists at 0x338290, by 8 bytes), gets 2 x the need + heap/16 (0x3382D8) more
// from Malloc_3151C8 and tries again. When Malloc fails it takes a node from a bigger free list instead; failing that
// it retries Malloc under the out-of-memory handler *0x33828C (with none: prints to the stream 0x681878, flushes,
// Run1F6858Then1F63A0_1F6980(1) and calls what that returns). Returns the chunk.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1095F0, ChunkAlloc_1095F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), arg(ctx, 1));
    const uint32_t kStart = 0x3382D0u, kEnd = 0x3382D4u, kHeap = 0x3382D8u, kLists = 0x338290u;
    auto listFor = [&](uint32_t bytes) { return kLists + ((bytes + 7) / 8 - 1) * 4; };
    for (;;)
    {
        const uint32_t countAt = g.ld32(frame.at(0));
        const uint32_t start = g.ld32(kStart);
        const uint32_t need = size * g.ld32(countAt);
        const uint32_t left = g.ld32(kEnd) - start;
        if (left >= need)
        {
            g.st32(kStart, start + need);
            ret(ctx, start);
            return;
        }
        if (left >= size) // as many whole nodes as are left
        {
            const uint32_t count = left / size;
            g.st32(countAt, count);
            const uint32_t from = g.ld32(kStart);
            g.st32(kStart, from + size * count);
            ret(ctx, from);
            return;
        }
        const uint32_t more = 2 * need + (((g.ld32(kHeap) >> 4) + 7) & ~7u);
        if (left != 0) // the leftover goes on its free list
        {
            const uint32_t list = listFor(left);
            g.st32(start, g.ld32(list));
            g.st32(list, g.ld32(kStart));
        }
        uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {more});
        g.st32(kStart, block);
        if (block == 0)
        {
            // a node from a free list of the same size or bigger
            bool found = false;
            for (uint32_t bytes = size; bytes <= 128; bytes += 8)
            {
                const uint32_t list = listFor(bytes);
                const uint32_t node = g.ld32(list);
                if (node != 0)
                {
                    g.st32(kEnd, node + bytes);
                    g.st32(list, g.ld32(node));
                    g.st32(kStart, node);
                    found = true;
                    break;
                }
            }
            if (found)
                continue;
            g.st32(kEnd, 0);
            block = call(rdram, ctx, runtime, 0x3151C8u, {more});
            if (block == 0)
            {
                uint32_t handler = g.ld32(0x33828Cu);
                do
                {
                    if (handler == 0)
                    {
                        const uint32_t os = call(rdram, ctx, runtime, 0x299248u, {0x681878u, 0x689CA8u});
                        call(rdram, ctx, runtime, 0x299850u, {os});
                        handler = call(rdram, ctx, runtime, 0x1F6980u, {1});
                    }
                    else
                        setReg(ctx, 4, 0x681878u);
                    call(rdram, ctx, runtime, handler);
                    block = call(rdram, ctx, runtime, 0x3151C8u, {more});
                    if (block == 0)
                        handler = g.ld32(0x33828Cu);
                } while (block == 0);
            }
            g.st32(kStart, block);
        }
        g.st32(kEnd, g.ld32(kStart) + more);
        g.st32(kHeap, g.ld32(kHeap) + more);
    }
}
