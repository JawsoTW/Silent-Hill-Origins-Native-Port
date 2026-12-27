// 0x31D808 _free_r (reent, mem) (newlib mallocr.c): nothing for 0; under the malloc lock (0x3155B0 / 0x315610) the chunk joins a free
// previous chunk (unlinked); next to the top (av +8, av = 0x6870C8) it becomes part of the top, and a top past
// trim_threshold (0x6874D0, 64-bit) is trimmed (malloc_trim 0x31DB00 with top_pad 0x6874D8); else it joins a free next
// chunk too (a chunk in the last-remainder bin av +8 just joins it), gets its size and footer, and is put in its bin:
// small sizes (under 0x200) at the front of bin size / 8 (its bit set in av +4), larger ones by size class, kept in
// size order inside the bin
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

// port 9708 (native/ps2x_mem_9700.c): the whole pages inside the free chunk this free ends in, that overlap the chunk
// just freed, are given back to the system (their content is never read again by malloc: only its headers are)
extern "C" void ps2xMemHeapFreed9708(const uint8_t *rdram, uint32_t chunk, uint32_t chunkEnd, uint32_t freedLo,
                                     uint32_t freedHi);

PS2X_DECOMP(0x31D808, _free_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t reent = arg(ctx, 0), mem = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c; it calls port 9708 too)
    {
        ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { ps2xFree9715(h, mem); return 0u; });
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3155B0u);
    const uint32_t av = 0x6870C8u, lastRemainder = av + 8;
    uint32_t p = mem - 8;
    const uint32_t head = g.ld32(p + 4);
    uint32_t size = head & ~1u;
    const uint32_t freedLo9708 = p, freedHi9708 = p + size; // port 9708
    const uint32_t next = p + size;
    const uint32_t nextSize = g.ld32(next + 4) & ~3u;
    auto unlink = [&](uint32_t chunk, uint32_t fd) {
        const uint32_t bk = g.ld32(chunk + 0xC);
        g.st32(fd + 0xC, bk);
        g.st32(bk + 8, fd);
    };
    if (next == g.ld32(av + 8))
    {
        // next to the top: becomes part of it
        size += nextSize;
        if (!(head & 1))
        {
            const uint32_t prevSize = g.ld32(mem - 8);
            p -= prevSize;
            size += prevSize;
            const uint32_t bk = g.ld32(p + 0xC), fd = g.ld32(p + 8);
            g.st32(fd + 0xC, bk);
            g.st32(bk + 8, fd);
        }
        g.st32(p + 4, size | 1);
        g.st32(av + 8, p);
        if (!(static_cast<uint64_t>(size) < g.ld64(0x6874D0u)))
            jal(rdram, ctx, runtime, 0x31DB00u, {reent, g.ld32(0x6874D8u)});
        {
            const uint32_t top = g.ld32(av + 8); // port 9708: the top after any trim
            const uint32_t topEnd = top + (g.ld32(top + 4) & ~3u); // (a trim leaves the rest past it unused too)
            ps2xMemHeapFreed9708(rdram, top, topEnd > freedHi9708 ? topEnd : freedHi9708, freedLo9708, freedHi9708);
        }
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        retVoid(ctx);
        return;
    }
    g.st32(next + 4, nextSize);
    bool inLastRemainder = false;
    if (!(head & 1))
    {
        const uint32_t prevSize = g.ld32(mem - 8);
        p -= prevSize;
        size += prevSize;
        const uint32_t fd = g.ld32(p + 8);
        if (fd == lastRemainder)
            inLastRemainder = true;
        else
            unlink(p, fd);
    }
    uint32_t sizeWord = size | 1;
    if (!(g.ld32(next + nextSize + 4) & 1))
    {
        size += nextSize;
        const uint32_t fd = g.ld32(next + 8);
        if (!inLastRemainder && fd == lastRemainder)
        {
            g.st32(fd + 0xC, p);
            inLastRemainder = true;
            g.st32(fd + 8, p);
            g.st32(p + 8, fd);
            g.st32(p + 0xC, fd);
        }
        else
            unlink(next, fd);
        sizeWord = size | 1;
    }
    g.st32(p + 4, sizeWord);
    g.st32(p + size, size);
    if (!inLastRemainder)
    {
        uint32_t index, bk, fd;
        if (size < 0x200)
        {
            index = size >> 3;
            g.st32(av + 4, g.ld32(av + 4) | (1u << (index >> 2)));
            bk = av + index * 8;
            fd = g.ld32(bk + 8);
        }
        else
        {
            const uint32_t k = size >> 9;
            if (k == 0)
                index = size >> 3;
            else if (k < 5)
                index = (size >> 6) + 0x38;
            else if (k < 0x15)
                index = k + 0x5B;
            else if (k < 0x55)
                index = (size >> 12) + 0x6E;
            else if (k < 0x155)
                index = (size >> 15) + 0x77;
            else if (k < 0x555)
                index = (size >> 18) + 0x7C;
            else
                index = 0x7E;
            const uint32_t bin = av + index * 8;
            fd = g.ld32(bin + 8);
            if (fd == bin)
            {
                bk = bin;
                g.st32(av + 4, g.ld32(av + 4) | (1u << (index >> 2)));
            }
            else
            {
                if (size < (g.ld32(fd + 4) & ~3u))
                {
                    fd = g.ld32(fd + 8);
                    while (fd != bin && size < (g.ld32(fd + 4) & ~3u))
                        fd = g.ld32(fd + 8);
                }
                bk = g.ld32(fd + 0xC);
            }
        }
        g.st32(p + 0xC, bk);
        g.st32(p + 8, fd);
        g.st32(bk + 8, p);
        g.st32(fd + 0xC, p);
    }
    ps2xMemHeapFreed9708(rdram, p, p + size, freedLo9708, freedHi9708); // port 9708
    jal(rdram, ctx, runtime, 0x315610u, {reent});
    retVoid(ctx);
}
