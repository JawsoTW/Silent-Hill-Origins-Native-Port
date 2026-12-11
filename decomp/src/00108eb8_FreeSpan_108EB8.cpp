// 0x108EB8 FreeSpan_108EB8(start): gives a span back to the span heap that holds it (0x6B4290 first, else
// 0x6B42B0; see AllocSpan_108A40), with interrupts off (DisableInterrupts_326E90 (0x326E90) ..
// EnableInterrupts_326EE0
// (0x326EE0)). The used span starting there (FindById8_10A308 (0x10A308)) is taken off the used vector and its size
// off
// +0x18; on the free vector it is joined with the span ending at its start (FindByValue8_10A3D8 (0x10A3D8)) and the
// one
// starting at its end (FindById8_10A308), and the joined span pushed back (InsertAux_109808 (0x109808) when full).
// Both
// vectors are then sorted (IntroSortPairs_10A050 (0x10A050) with depth 2 * log2 of the count, then
// SortPairsInsertion_10AE40 (0x10AE40)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108EB8, FreeSpan_108EB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t start = arg(ctx, 0);
    const Frame frame(ctx, 0xC0);
    const uint32_t span = frame.at(0), key = frame.at(0x10), probe = frame.at(0x20);
    const uint32_t key2 = frame.at(0x30), key3 = frame.at(0x40);
    call(rdram, ctx, runtime, 0x326E90u);
    // erase the pair at `at` from vector v, the pairs after it moved down through register `reg`
    auto erase = [&](uint32_t v, uint32_t at, int reg) {
        const uint32_t end = g.ld32(v + 4);
        if (at + 8 != end)
        {
            for (int32_t n = static_cast<int32_t>(end - (at + 8)) >> 3, k = 0; k < n; ++k)
            {
                const uint64_t moved = g.ld64(at + 8 + 8 * k);
                g.st64(at + 8 * k, moved);
                setReg64(ctx, reg, moved);
            }
        }
        g.st32(v + 4, g.ld32(v + 4) - 8);
    };
    // sorts vector v
    auto sortPairs = [&](uint32_t begin, uint32_t end) {
        if (begin == end)
            return;
        int32_t count = static_cast<int32_t>(end - begin) >> 3;
        uint32_t log2 = 0;
        while (count != 1)
        {
            count >>= 1;
            ++log2;
        }
        call(rdram, ctx, runtime, 0x10A050u, {begin, end, 0, log2 * 2});
        call(rdram, ctx, runtime, 0x10AE40u, {begin, end});
    };
    // gives the span back to one heap; false when that heap does not hold it
    auto freeIn = [&](uint32_t heap, int keyReg) {
        const uint32_t used = heap + 0x0, free = heap + 0xC;
        g.st8(span + 1, 0);
        g.st32(span + 4, start);
        g.st64(key, g.ld64(span));
        if (keyReg != 0)
            setReg64(ctx, keyReg, g.ld64(span)); // the register the game moves the key through
        const uint32_t it = call(rdram, ctx, runtime, 0x10A308u, {g.ld32(used + 0), g.ld32(used + 4), key, 0});
        if (it == g.ld32(used + 4))
            return false;
        g.st64(span, g.ld64(it));
        const uint32_t from = g.ld32(span + 0), to = g.ld32(span + 4);
        g.st32(heap + 0x18, g.ld32(heap + 0x18) - (to - from));
        // join the free span that ends at its start
        g.st32(probe + 4, from);
        g.st8(probe + 1, 0);
        g.st64(key2, g.ld64(probe));
        setReg64(ctx, 8, g.ld64(probe)); // t0: left by the copy
        const uint32_t before = call(rdram, ctx, runtime, 0x10A3D8u, {g.ld32(free + 0), g.ld32(free + 4), key2, 0});
        if (before != g.ld32(free + 4))
        {
            g.st32(span + 0, g.ld32(before + 0));
            erase(free, before, 5);
        }
        // and the one that starts at its end
        g.st32(probe + 4, g.ld32(span + 4));
        g.st8(probe + 1, 0);
        g.st64(key3, g.ld64(probe));
        setReg64(ctx, 9, g.ld64(probe)); // t1: left by the copy
        const uint32_t after = call(rdram, ctx, runtime, 0x10A308u, {g.ld32(free + 0), g.ld32(free + 4), key3, 0});
        if (after != g.ld32(free + 4))
        {
            g.st32(span + 4, g.ld32(after + 4));
            erase(free, after, 9);
        }
        // push the joined span back
        const uint32_t end = g.ld32(free + 4);
        if (end == g.ld32(free + 8))
            call(rdram, ctx, runtime, 0x109808u, {free, end, span});
        else
        {
            if (end != 0)
            {
                g.st64(end, g.ld64(span));
                setReg64(ctx, 8, g.ld64(span)); // t0: left by the copy
            }
            g.st32(free + 4, g.ld32(free + 4) + 8);
        }
        erase(used, it, 5);
        sortPairs(g.ld32(free + 0), g.ld32(free + 4));
        sortPairs(g.ld32(used + 0), g.ld32(used + 4));
        return true;
    };
    if (!freeIn(0x6B4290u, 0))
        freeIn(0x6B42B0u, 9);
    call(rdram, ctx, runtime, 0x326EE0u);
    retVoid(ctx);
}
