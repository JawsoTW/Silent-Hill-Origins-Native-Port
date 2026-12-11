// 0x109808 InsertAux_109808(vec, pos, value): inserts the 8-byte value at pos in a vector of 8-byte items (+0 begin,
// +4 end, +8 capacity), the library's insert helper. With room left the items from pos on move up one. Otherwise a
// new
// block twice the size (1 item when empty) is taken: over 0x80 bytes from Malloc_3151C8 (0x3151C8), which retries
// through the out-of-memory handler at 0x33828C (with none it prints the message and exits); 0x80 or less from the
// small-block free lists at 0x338290 (one per 8-byte size), refilled by func_1095F0 (0x1095F0), which answers a count
// of blocks through its 2nd argument that are chained into the list. The items before pos, the value and the items
// after are copied over, and the old block goes back (Free_315218 (0x315218), or the free list). Returns the item
// moved
// last, or the new capacity end.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x109808, InsertAux_109808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t vec = arg(ctx, 0), pos = arg(ctx, 1), value = arg(ctx, 2);
    const Frame frame(ctx, 0xC0);
    const uint32_t kFreeLists = 0x338290u;
    const uint32_t end = g.ld32(vec + 4);
    if (end != g.ld32(vec + 8))
    {
        if (end != 0)
            g.stu64(end, g.ldu64(end - 8)); // a copy of the last item, one further on
        uint32_t to = g.ld32(vec + 4);
        uint32_t from = to - 8;
        g.st32(vec + 4, to + 8);
        g.stu64(frame.at(0), g.ldu64(value));
        for (int32_t n = static_cast<int32_t>(from - pos) >> 3; n > 0; --n)
        {
            to -= 8;
            from -= 8;
            g.stu64(to, g.ldu64(from));
        }
        g.stu64(pos, g.ldu64(frame.at(0)));
        ret(ctx, to);
        return;
    }
    const int32_t size = static_cast<int32_t>(end - g.ld32(vec)) >> 3;
    const uint32_t count = size != 0 ? static_cast<uint32_t>(size) << 1 : 1u;
    uint32_t mem = 0, bytes = 0;
    if (count != 0)
    {
        bytes = count << 3;
        if (bytes > 0x80)
        {
            mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
            while (mem == 0)
            {
                uint32_t handler = g.ld32(0x33828Cu);
                setReg(ctx, 4, 0x681878u);
                if (handler == 0)
                {
                    const uint32_t os = call(rdram, ctx, runtime, 0x299248u, {0x681878u, 0x689CA8u});
                    call(rdram, ctx, runtime, 0x299850u, {os});
                    handler = call(rdram, ctx, runtime, 0x1F6980u, {1});
                }
                setReg(ctx, 2, handler);
                call(rdram, ctx, runtime, handler);
                mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
            }
        }
        else
        {
            const uint32_t rounded = bytes + 7;
            const uint32_t slot = kFreeLists + ((rounded >> 3) - 1) * 4;
            const uint32_t head = g.ld32(slot);
            if (head != 0)
            {
                g.st32(slot, g.ld32(head));
                mem = head;
            }
            else
            {
                const uint32_t countAt = frame.at(0x10);
                g.st32(countAt, 20);
                const uint32_t blockSize = rounded & ~7u;
                const uint32_t chunk = call(rdram, ctx, runtime, 0x1095F0u, {blockSize, countAt});
                setReg(ctx, 7, chunk);
                const uint32_t got = g.ld32(countAt);
                if (got != 1)
                {
                    // the first block is the caller's; the rest are chained into the free list
                    uint32_t at = chunk + blockSize;
                    g.st32(kFreeLists + ((blockSize >> 3) - 1) * 4, at);
                    uint32_t next = at + blockSize;
                    uint32_t n = 1;
                    if (got - 1 != 1)
                    {
                        do
                        {
                            g.st32(at, next);
                            ++n;
                            at = next;
                            next = at + blockSize;
                        } while (g.ld32(countAt) - 1 != n);
                    }
                    g.st32(at, 0);
                }
                mem = chunk;
            }
        }
    }
    uint32_t out = mem;
    for (uint32_t in = g.ld32(vec); in != pos; in += 8, out += 8)
        if (out != 0)
            g.stu64(out, g.ldu64(in));
    if (out != 0)
    {
        const uint64_t item = g.ldu64(value);
        g.stu64(out, item);
        setReg64(ctx, 8, item); // t0: left from the copy
    }
    const uint32_t oldEnd = g.ld32(vec + 4);
    uint32_t newEnd = out + 8;
    for (uint32_t in = pos; in != oldEnd; in += 8, newEnd += 8)
        if (newEnd != 0)
            g.stu64(newEnd, g.ldu64(in));
    const uint32_t oldBegin = g.ld32(vec), cap = g.ld32(vec + 8);
    const int32_t oldCount = static_cast<int32_t>(cap - oldBegin) >> 3;
    if (oldCount != 0)
    {
        const uint32_t oldBytes = static_cast<uint32_t>(oldCount) << 3;
        if (oldBytes > 0x80)
        {
            setReg(ctx, 6, cap);
            call(rdram, ctx, runtime, 0x315218u, {oldBegin, oldBegin});
        }
        else
        {
            const uint32_t slot = kFreeLists + ((oldBytes >> 3) - 1) * 4;
            g.st32(oldBegin, g.ld32(slot));
            g.st32(slot, oldBegin);
        }
    }
    const uint32_t newCap = mem + bytes;
    g.st32(vec + 4, newEnd);
    g.st32(vec + 8, newCap);
    g.st32(vec, mem);
    ret(ctx, newCap);
}
