// 0x24C458 RwFreeListAlloc24C458(list, hint): takes an entry from a free list (layout as for 0x24C638
// RwFreeListFree: +0 entry size, +4 entries per block, +8 bitmap size, +0xC alignment, +0x10 the block ring; each
// block: +0 next, +4 prev, +8 the bitmap, one bit per entry, high bit first, then the aligned entries).
// Walks the blocks and their bitmaps for the first clear bit, skipping full bytes (0xFF) and stopping a block's scan
// once its entry count is used up; sets that bit and returns
//   align_up(block + 8 + bitmap size, alignment) + index * entry size.
// With no clear bit (or an entry that works out to address 0) it allocates a new block (memoryFuncs malloc at
// 0x730FC8 + 0x108 with hint: entries * size + 8 + bitmap size + alignment - 1), clears its bitmap (0x3124F4
// memset), links it at the front of the ring, marks entry 0 used and returns it. 0 when the malloc fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24C458, RwFreeListAlloc24C458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t list = reg64(ctx, 4), hint = reg64(ctx, 5);
    const uint32_t l = reg(ctx, 4);
    const uint32_t ring = l + 0x10u, bitmapSize = g.ld32(l + 0x8u);
    // the registers the game leaves behind (it scans in temporaries): start from what they hold now
    uint64_t v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    uint64_t t[8], s0 = reg64(ctx, 16), t8 = reg64(ctx, 24);
    for (int i = 0; i < 8; ++i)
        t[i] = reg64(ctx, 8 + i);
    uint32_t entry = 0; // a0
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    uint32_t block = g.ld32(ring);
    if (block != ring)
    {
        const uint32_t header = bitmapSize + 8u;
        t8 = sext(header);
        v0 = sext(block + 8u);
        while (true)
        {
            int32_t left = static_cast<int32_t>(g.ld32(l + 0x4u)); // entries this block still has to look at
            uint32_t byteIndex = 0;
            bool next = false; // the block pointer already moved on (an entry was found)
            if (bitmapSize != 0)
            {
                uint32_t cursor = static_cast<uint32_t>(v0);
                s0 = 0xFF;
                const uint32_t data = block + header;
                a2 = sext(data);
                do
                {
                    const uint8_t bits = g.ld8(cursor);
                    t[2] = bits;
                    if (bits == 0xFF)
                        left -= 8;
                    else
                    {
                        uint32_t bit = 0;
                        if (left != 0)
                        {
                            t[6] = 0x80;
                            v0 = 0x80u >> bit;
                            while (true)
                            {
                                const uint32_t mask = static_cast<uint32_t>(v0) & 0xFFu;
                                a3 = mask;
                                v1 = bits & mask;
                                if (v1 == 0)
                                {
                                    // a free entry: mark it used
                                    g.st8(cursor, static_cast<uint8_t>(mask | g.ld8(cursor)));
                                    const uint32_t size = g.ld32(l + 0x0u), align = g.ld32(l + 0xCu);
                                    a1 = sext(size);
                                    const uint32_t offset = mult(byteIndex * 8u + bit, size);
                                    const uint32_t first = (data + align - 1u) & (0u - align);
                                    v1 = sext(0u - align);
                                    entry = first + offset;
                                    v0 = sext(first);
                                    break;
                                }
                                ++bit;
                                --left;
                                if (bit >= 8)
                                {
                                    v0 = 0;
                                    break;
                                }
                                v0 = 0x80u >> bit;
                                if (left == 0)
                                    break;
                            }
                        }
                        t[0] = bit;
                    }
                    if (entry != 0)
                    {
                        block = g.ld32(block);
                        next = true;
                        break;
                    }
                    ++byteIndex;
                    ++cursor;
                } while (byteIndex < bitmapSize);
                t[3] = sext(cursor);
            }
            t[1] = sext(static_cast<uint32_t>(left));
            t[4] = byteIndex;
            if (!next)
                block = g.ld32(block);
            if (block == ring)
                break;
            v0 = sext(block + 8u);
            if (entry != 0)
                break;
        }
    }
    t[5] = sext(block);
    t[7] = sext(ring);

    setReg64(ctx, 16, s0);
    setReg64(ctx, 17, list);
    setReg64(ctx, 18, sext(bitmapSize));
    setReg64(ctx, 24, t8);
    setReg64(ctx, 25, hint);
    uint64_t result = entry;
    if (entry == 0)
    {
        // no free entry: a new block
        const uint32_t align = g.ld32(l + 0xCu);
        const uint32_t size = mult(g.ld32(l + 0x4u), g.ld32(l + 0x0u)) + 8u + bitmapSize + align - 1u;
        setReg(ctx, 4, size);
        setReg64(ctx, 5, hint);
        setReg(ctx, 6, align);
        setReg64(ctx, 7, a3);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 8 + i, t[i]);
        setReg(ctx, 3, 0x730000u);
        const uint32_t malloc = g.ld32(0x7310D0u);
        setReg(ctx, 2, malloc);
        call(rdram, ctx, runtime, malloc, {});
        const uint64_t newBlock = reg64(ctx, 2);
        setReg64(ctx, 16, newBlock);
        result = 0;
        if (newBlock != 0)
        {
            const uint32_t b = static_cast<uint32_t>(newBlock);
            call(rdram, ctx, runtime, 0x3124F4u, {b + 8u, 0u, bitmapSize}); // clear the bitmap
            const uint32_t oldFirst = g.ld32(ring);
            g.st32(b + 0x4u, ring);
            g.st32(b + 0x0u, oldFirst);
            g.st32(g.ld32(ring) + 0x4u, b);
            g.st32(ring, b);
            g.st8(b + 0x8u, 0x80); // entry 0 used
            const uint32_t newAlign = g.ld32(l + 0xCu);
            const uint32_t end = b + bitmapSize + 8u + newAlign - 1u;
            result = sext(end & (0u - newAlign));
            setReg(ctx, 3, end);
            setReg(ctx, 5, 0x80);
            setReg64(ctx, 4, result);
        }
    }
    else
    {
        setReg64(ctx, 3, v1);
        setReg64(ctx, 4, sext(entry));
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 8 + i, t[i]);
        result = sext(entry);
    }
    (void)v0;
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
