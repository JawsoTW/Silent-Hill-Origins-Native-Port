// 0x1EDA48 ReadPairArray_1EDA48(stream): reads an array of pair entries (the reader for PairArraySize 0x1EDFA8).
// Reads the count (0x249EF8 RwStreamReadInt32(stream, &count, 4)); allocates the array (0x1EC0D8 NewArrayHeader)
// and marks it (+0 = 1). Then for each entry: reads its two tables (0x1E3880 ReadTable, twice; a missing one
// returns 0 at once), takes its kind from the first table (0x1E3B80 OffsetTableEntry8(first, 1)), allocates the
// entry from the allocator (0x24CB50, its first function) with the kind's size (0x2C for kinds 0-2 and 4, 0x38 for
// 3 and 5, 0x18 for 6 and 7, 0x10 otherwise), clears it and stores {kind, first, second} at +0 / +4 / +8.
// Next each entry is set up by its kind (0x1EC668, 0x1EB6C0, 0x1EB808, 0x1EB9C8, 0x1EC6B8, 0x1EA3B0, 0x1EBB00,
// 0x1EBB00; the game goes through the jump tables at 0x6A1EC0 and 0x6A1EE0); entries of kind 0-3 get +0x28 =
// 0x1EC4E8(i, array); finally both tables of every entry are released (0x1E3A40) and cleared. Returns the array.
// Starts past four dead instructions of the 0x1EDA38 entry. 0xB0-byte frame: count +0, stream +4, ra +0x10,
// fp +0x20, s7 .. s0 +0x30 .. +0xA0 (128-bit saves).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x1EDA48, ReadPairArray_1EDA48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    for (int k = 0; k < 8; ++k)
        sq(16 + k, sp + 0xA0u - k * 0x10u); // s0 +0xA0 .. s7 +0x30
    sq(30, sp + 0x20u);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int k = 0; k < 8; ++k)
            lq(16 + k, sp + 0xA0u - k * 0x10u);
        lq(30, sp + 0x20u);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    g.st32(sp + 4u, arg(ctx, 0));
    g.st32(sp + 0u, 0u);
    setReg(ctx, 6, 4u);
    setReg(ctx, 5, sp);
    if (call(rdram, ctx, runtime, 0x249EF8u) == 0) // RwStreamReadInt32(stream, &count, 4)
        return finish(0);
    setReg(ctx, 4, g.ld32(sp));
    const uint32_t array = call(rdram, ctx, runtime, 0x1EC0D8u); // NewArrayHeader(count)
    setReg64(ctx, 30, reg64(ctx, 2));
    if (array == 0)
        return finish(reg64(ctx, 30));
    uint32_t slots = g.ld32(array + 8u);
    g.st32(array, 1u);
    const int32_t count = static_cast<int32_t>(g.ld32(sp));
    setReg(ctx, 22, static_cast<uint32_t>(count));
    for (int32_t i = 0; i < count; ++i)
    {
        setReg(ctx, 4, g.ld32(sp + 4u));
        const uint32_t first = call(rdram, ctx, runtime, 0x1E3880u); // ReadTable(stream)
        setReg64(ctx, 21, reg64(ctx, 2));
        if (first == 0)
            return finish(0);
        setReg(ctx, 4, g.ld32(sp + 4u));
        const uint32_t second = call(rdram, ctx, runtime, 0x1E3880u);
        setReg64(ctx, 23, reg64(ctx, 2));
        setReg64(ctx, 4, reg64(ctx, 21));
        if (second == 0)
            return finish(0);
        setReg(ctx, 5, 1u);
        const uint32_t kind = call(rdram, ctx, runtime, 0x1E3B80u); // OffsetTableEntry8(first, 1)
        setReg64(ctx, 20, reg64(ctx, 2));
        uint32_t size = 0x10u;
        if (kind < 8u)
        {
            static constexpr uint32_t kCase[8] = {0x1EDB1Cu, 0x1EDB1Cu, 0x1EDB1Cu, 0x1EDB24u,
                                                  0x1EDB1Cu, 0x1EDB24u, 0x1EDB2Cu, 0x1EDB2Cu};
            static constexpr uint32_t kSize[8] = {0x2Cu, 0x2Cu, 0x2Cu, 0x38u, 0x2Cu, 0x38u, 0x18u, 0x18u};
            setReg(ctx, 3, 0x6A1EC0u + kind * 4u);
            setReg(ctx, 4, kCase[kind]); // the jump table's case address
            size = kSize[kind];
        }
        setReg(ctx, 17, size);
        setReg(ctx, 18, static_cast<uint32_t>(i + 1));
        const uint32_t allocator = call(rdram, ctx, runtime, 0x24CB50u);
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, size);
        const uint32_t entry = call(rdram, ctx, runtime, g.ld32(allocator)); // allocator->alloc(size, 0)
        setReg64(ctx, 16, reg64(ctx, 2));
        setReg(ctx, 6, size);
        setReg(ctx, 5, 0u);
        setReg64(ctx, 4, reg64(ctx, 16));
        call(rdram, ctx, runtime, 0x3124F4u); // memset(entry, 0, size)
        g.st32(entry + 4u, first);
        g.st32(entry + 8u, second);
        g.st32(entry + 0u, kind);
        g.st32(slots, entry);
        slots += 4u;
        setReg(ctx, 19, slots);
    }
    // set each entry up by its kind
    slots = g.ld32(array + 8u);
    setReg(ctx, 19, slots);
    for (int32_t i = 0; i < count; ++i, slots += 4u)
    {
        static constexpr uint32_t kSetup[8] = {0x1EC668u, 0x1EB6C0u, 0x1EB808u, 0x1EB9C8u,
                                               0x1EC6B8u, 0x1EA3B0u, 0x1EBB00u, 0x1EBB00u};
        const uint32_t entry = g.ld32(slots);
        setReg(ctx, 5, entry);
        const uint32_t kind = g.ld32(entry);
        setReg(ctx, 3, kind);
        setReg(ctx, 18, static_cast<uint32_t>(i + 1));
        setReg(ctx, 19, slots + 4u);
        if (kind >= 8u)
            continue;
        setReg(ctx, 2, 0x6A1EE0u);
        setReg(ctx, 3, 0x6A1EE0u + kind * 4u);
        setReg(ctx, 4, entry);
        call(rdram, ctx, runtime, kSetup[kind]);
    }
    slots = g.ld32(array + 8u);
    for (int32_t i = 0; i < count; ++i, slots += 4u)
    {
        const uint32_t entry = g.ld32(slots);
        setReg(ctx, 16, entry);
        setReg(ctx, 4, static_cast<uint32_t>(i));
        setReg(ctx, 19, slots + 4u);
        if (g.ld32(entry) < 4u)
        {
            setReg(ctx, 5, array);
            g.st32(entry + 0x28u, call(rdram, ctx, runtime, 0x1EC4E8u)); // Run1EA090IfBelow4(i, array)
        }
        setReg(ctx, 18, static_cast<uint32_t>(i + 1));
    }
    slots = g.ld32(array + 8u);
    setReg(ctx, 19, slots);
    for (int32_t left = count; left > 0;)
    {
        const uint32_t entry = g.ld32(slots);
        setReg(ctx, 16, entry);
        --left;
        setReg(ctx, 18, static_cast<uint32_t>(left));
        slots += 4u;
        setReg(ctx, 19, slots);
        setReg(ctx, 4, g.ld32(entry + 4u));
        call(rdram, ctx, runtime, 0x1E3A40u);
        g.st32(entry + 4u, 0u);
        setReg(ctx, 4, g.ld32(entry + 8u));
        call(rdram, ctx, runtime, 0x1E3A40u);
        g.st32(entry + 8u, 0u);
    }
    finish(reg64(ctx, 30));
}
