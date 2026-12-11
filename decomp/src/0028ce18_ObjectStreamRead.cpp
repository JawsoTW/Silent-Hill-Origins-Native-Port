// 0x28CE18 ObjectStreamRead(object, stream, dictionary): reads the object's shared data: with a dictionary its index
// (0x24D518, 4 bytes; any other result returns 0) picks it from the dictionary's table, without one 0x28C4A8(stream)
// reads it. Clears bit 0 of +8, then copies the word at +4 of each of the shared part's entries (part = shared[8],
// count +0x24, pointers +0x20) into a new count * 4 list (*(0x7310D0), flags 0x30190; +0xB4, 0 without entries).
// The shared data goes to +0xB0 with its reference count (+4) raised; when there is none a new one is made
// {array 0x24A160(0xC, 0x301A4), 1, 0} (+0xB4 = 0). Then bit 0 of +8 is set and +0xB8 gets a new object (0x2552E0)
// with a fresh frame (0x226248, 0x287680, 0x2267A0(frame, that, 0), 0x255FC0) and the shared part (0x255408(object,
// part, 0)). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28CE18, ObjectStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the index at +0
    constexpr uint32_t kAlloc = 0x7310D0u, kFlags = 0x30190u;
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1), dictionary = arg(ctx, 2);
    const uint32_t indexAt = stackFrame.at(0);

    uint32_t shared;
    if (dictionary != 0)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, indexAt, 4}) != 4)
            return ret(ctx, 0);
        shared = g.ld32(g.ld32(dictionary) + (g.ld32(indexAt) << 2));
    }
    else
        shared = call(rdram, ctx, runtime, 0x28C4A8u, {stream});

    g.st32(object + 8u, g.ld32(object + 8u) & ~1u);
    const uint32_t part = g.ld32(shared + 8u);
    const uint32_t count = g.ld32(part + 0x24u);
    uint32_t list = 0;
    if (count != 0)
    {
        list = call(rdram, ctx, runtime, g.ld32(kAlloc), {count << 2, kFlags});
        for (uint32_t i = 0; i < count; ++i)
        {
            // an unaligned word copy (lwl / lwr, swl / swr)
            const uint32_t from = g.ld32(g.ld32(part + 0x20u) + i * 4u) + 4u;
            for (uint32_t b = 0; b < 4; ++b)
                g.st8(list + i * 4u + b, g.ld8(from + b));
        }
        // the copy loop's counters are left in a0-a3
        setReg(ctx, 4, list + (count << 2));
        setReg(ctx, 5, count << 2);
        setReg(ctx, 6, count);
        setReg(ctx, 7, 0);
    }
    g.st32(object + 0xB4u, list);
    if (shared != 0)
    {
        g.st32(object + 0xB0u, shared);
        g.st32(shared + 4u, g.ld32(shared + 4u) + 1u);
    }
    else
    {
        const uint32_t made = call(rdram, ctx, runtime, g.ld32(kAlloc), {0xC, kFlags});
        g.st32(made + 4u, 1);
        g.st32(made, call(rdram, ctx, runtime, 0x24A160u, {0xC, 0x301A4u}));
        g.st32(made + 8u, 0);
        g.st32(object + 0xB0u, made);
        g.st32(object + 0xB4u, 0);
    }
    g.st32(object + 8u, g.ld32(object + 8u) | 1u);
    const uint32_t frame = call(rdram, ctx, runtime, 0x226248u);
    const uint32_t root = call(rdram, ctx, runtime, 0x287680u);
    call(rdram, ctx, runtime, 0x2267A0u, {frame, root, 0});
    const uint32_t made = call(rdram, ctx, runtime, 0x2552E0u);
    call(rdram, ctx, runtime, 0x255FC0u, {made, frame});
    call(rdram, ctx, runtime, 0x255408u, {made, g.ld32(shared + 8u), 0});
    g.st32(object + 0xB8u, made);
    return ret(ctx, object);
}
