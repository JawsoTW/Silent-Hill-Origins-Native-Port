// 0x10A4A8 StaticInitMemoryRanges_10A4A8(initialize, priority): the static constructor / destructor of two globals at
// 0x6B4290 and
// 0x6B42B0, each two vectors of 8-byte ranges (+0 and +0xC: begin, end, capacity) and two words +0x18, +0x1C.
// Only for priority 0xFFFF. Building, each is cleared, its first vector given room for 256 / 32 ranges
// (Malloc_3151C8, retried through the out-of-memory handler at 0x33828C) and its second for 64 / 16 (the second
// one's 0x80 bytes from the small-block free list 0x338290 + 0x3C, refilled by func_1095F0), then the range
// (0x5400, 0x1E0000) / (0x1E0000, 0x200000) is pushed (InsertAux_109808 when full); +0x1C = 0x1DAC00 / 0x20000.
// Destroying, the four vectors' blocks go back (Free_315218 over 0x80 bytes, else the free list for their size).
// v0 at the end is what the game leaves there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10A4A8, StaticInitMemoryRanges_10A4A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t initialize = arg(ctx, 0), priority = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t kFreeLists = 0x338290u, kFirst = 0x6B4290u, kSecond = 0x6B42B0u;
    const uint32_t range = frame.at(0x20), countAt = frame.at(0x30);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    // Malloc_3151C8, trying again after the out-of-memory handler (with none: the message, then exit)
    auto allocate = [&](uint32_t bytes) {
        uint32_t mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
        while (mem == 0)
        {
            uint32_t handler = g.ld32(0x33828Cu);
            setReg(ctx, 4, 0x681878u);
            if (handler == 0)
            {
                const uint32_t os = call(rdram, ctx, runtime, 0x299248u, {0x681878u, 0x689CA8u}); // "out of memory"
                call(rdram, ctx, runtime, 0x299850u, {os});
                handler = call(rdram, ctx, runtime, 0x1F6980u, {1});
            }
            setReg(ctx, 2, handler);
            call(rdram, ctx, runtime, handler);
            mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
        }
        return mem;
    };
    // a vector's block given back: Free_315218 over 0x80 bytes, else onto the free list for its size; answers v0
    auto release = [&](uint32_t vec) {
        const uint32_t begin = g.ld32(vec);
        const int32_t count = static_cast<int32_t>(g.ld32(vec + 8) - begin) >> 3;
        if (count == 0)
            return 0u;
        const uint32_t bytes = static_cast<uint32_t>(count) << 3;
        if (bytes > 0x80)
            return call(rdram, ctx, runtime, 0x315218u, {begin});
        const uint32_t slot = kFreeLists + ((bytes >> 3) - 1) * 4;
        g.st32(begin, g.ld32(slot));
        g.st32(slot, begin);
        return slot;
    };
    // the items moved to a new block (none where it is 0)
    auto moveItems = [&](uint32_t from, uint32_t end, uint32_t to) {
        for (; from != end; from += 8, to += 8)
            if (to != 0)
                g.stu64(to, g.ldu64(from));
    };
    auto pushBack = [&](uint32_t vec, uint32_t low, uint32_t high) {
        g.st32(range, low);
        g.st32(range + 4, high);
        const uint32_t end = g.ld32(vec + 4);
        if (end != g.ld32(vec + 8))
        {
            if (end != 0)
                g.stu64(end, g.ldu64(range));
            g.st32(vec + 4, g.ld32(vec + 4) + 8);
        }
        else
            call(rdram, ctx, runtime, 0x109808u, {vec, end, range});
    };
    // a cleared vector given room for `count` ranges from Malloc (it was empty, so nothing moves)
    auto reserveEmpty = [&](uint32_t vec, uint32_t count) {
        const uint32_t mem = allocate(count * 8);
        release(vec);
        g.st32(vec + 8, mem + count * 8);
        g.st32(vec + 4, mem);
        g.st32(vec, mem);
    };

    if (initialize == 0)
    {
        // destroying: the blocks of both globals' vectors go back, the second global's first
        release(kSecond + 0xC);
        release(kSecond);
        release(kFirst + 0xC);
        setReg(ctx, 2, release(kFirst));
        retVoid(ctx);
        return;
    }

    // the first global
    g.st32(kFirst, 0);
    g.st32(kFirst + 4, 0);
    g.st32(kFirst + 0x14, 0);
    g.st32(kFirst + 8, 0);
    g.st32(kFirst + 0xC, 0);
    g.st32(kFirst + 0x10, 0);
    reserveEmpty(kFirst, 256);
    {
        const uint32_t vec = kFirst + 0xC, begin = g.ld32(vec);
        if (static_cast<uint32_t>(static_cast<int32_t>(g.ld32(vec + 8) - begin) >> 3) < 0x40) // room for under 64
        {
            const uint32_t end = g.ld32(vec + 4);
            const int32_t size = static_cast<int32_t>(end - begin) >> 3;
            const uint32_t mem = allocate(0x200);
            moveItems(begin, end, mem);
            release(vec);
            g.st32(vec + 8, mem + 0x200);
            g.st32(vec + 4, mem + (static_cast<uint32_t>(size) << 3));
            g.st32(vec, mem);
        }
        pushBack(vec, 0x5400, 0x1E0000);
    }

    // the second global
    g.st32(kFirst + 0x1C, 0x1DAC00);
    g.st32(kSecond, 0);
    g.st32(kSecond + 0x14, 0);
    g.st32(kFirst + 0x18, 0);
    g.st32(kSecond + 4, 0);
    g.st32(kSecond + 8, 0);
    g.st32(kSecond + 0xC, 0);
    g.st32(kSecond + 0x10, 0);
    reserveEmpty(kSecond, 32);
    {
        const uint32_t vec = kSecond + 0xC, begin = g.ld32(vec);
        if (static_cast<uint32_t>(static_cast<int32_t>(g.ld32(vec + 8) - begin) >> 3) < 0x10) // room for under 16
        {
            const uint32_t end = g.ld32(vec + 4);
            const int32_t size = static_cast<int32_t>(end - begin) >> 3;
            // 0x80 bytes: the head of the free list for that size, or a new chunk of 0x80-byte blocks
            const uint32_t slot = kFreeLists + 0x3C;
            uint32_t mem = g.ld32(slot);
            if (mem != 0)
                g.st32(slot, g.ld32(mem));
            else
            {
                g.st32(countAt, 20);
                const uint32_t chunk = call(rdram, ctx, runtime, 0x1095F0u, {0x80, countAt});
                const uint32_t got = g.ld32(countAt);
                if (got != 1)
                {
                    // the first block is ours; the rest are chained into the free list
                    uint32_t at = chunk + 0x80;
                    g.st32(slot, at);
                    if (got - 1 == 1)
                        g.st32(chunk + 0x80, 0);
                    else
                    {
                        uint32_t next = chunk + 0x100;
                        uint32_t n = 1;
                        do
                        {
                            g.st32(at, next);
                            ++n;
                            at = next;
                            next = at + 0x80;
                        } while (g.ld32(countAt) - 1 != n);
                        g.st32(at, 0);
                    }
                }
                mem = chunk;
            }
            moveItems(begin, end, mem);
            release(vec);
            g.st32(vec + 8, mem + 0x80);
            g.st32(vec + 4, mem + (static_cast<uint32_t>(size) << 3));
            g.st32(vec, mem);
        }
        pushBack(vec, 0x1E0000, 0x200000);
    }
    g.st32(kSecond + 0x18, 0);
    g.st32(kSecond + 0x1C, 0x20000);
    ret(ctx, 0x20000);
}
