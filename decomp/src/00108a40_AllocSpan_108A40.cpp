// 0x108A40 AllocSpan_108A40(size): takes size (rounded up to 0x80) from one of two span heaps: the one at
// 0x6B4290 when there is a name at 0x338288 that does not begin with "do_" (strstr_317470 (0x317470)), else the one
// at 0x6B42B0. A heap has
// two vectors of [start, end) pairs (8 bytes): used at +0 and free at +0xC (begin, end, capacity), and +0x18 the
// bytes
// in use. The first free span big enough (FindSpanAtLeast_1094B0 (0x1094B0)) is split: its front goes onto the used
// vector, it is taken out of the free vector, and what is left goes back onto it (InsertAux_109808 (0x109808) when a
// vector is full); both vectors are then sorted (IntroSortPairs_10A050 (0x10A050) with depth 2 * log2 of the count,
// then SortPairsInsertion_10AE40 (0x10AE40)). Returns the start, or 0 when nothing is free.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108A40, AllocSpan_108A40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = (arg(ctx, 0) + 0x7F) & 0xFFFFFF80u;
    const Frame frame(ctx, 0x90);
    const uint32_t taken = frame.at(0), key = frame.at(0x10), rest = frame.at(0x20);
    const uint32_t name = g.ld32(0x338288u);
    // a name that does not begin with "do_" picks the other heap
    const bool other = name != 0 && call(rdram, ctx, runtime, 0x317470u, {name, 0x689CA0u}) != g.ld32(0x338288u);
    const uint32_t heap = other ? 0x6B4290u : 0x6B42B0u;
    const uint32_t used = heap + 0x0, free = heap + 0xC;
    const int copyReg = other ? 8 : 7; // the register the game moves pairs through: t0 / a3
    // the key: the stack word (its 2nd byte cleared) and the size
    g.st8(taken + 1, 0);
    g.st32(taken + 4, size);
    g.st64(key, g.ld64(taken));
    const uint32_t span = call(rdram, ctx, runtime, 0x1094B0u, {g.ld32(free + 0), g.ld32(free + 4), key, 0});
    if (span == g.ld32(free + 4))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(taken + 0, g.ld32(span + 0));
    g.st32(taken + 4, g.ld32(span + 0) + size);
    g.st32(rest + 0, g.ld32(span + 0) + size);
    g.st32(rest + 4, g.ld32(span + 4));
    // push_back of the pair at `pair` onto vector v
    auto pushBack = [&](uint32_t v, uint32_t pair, bool moveReg) {
        const uint32_t end = g.ld32(v + 4);
        if (end == g.ld32(v + 8))
        {
            call(rdram, ctx, runtime, 0x109808u, {v, end, pair});
            return;
        }
        if (end != 0)
        {
            g.st64(end, g.ld64(pair));
            if (moveReg)
                setReg64(ctx, copyReg, g.ld64(pair));
        }
        g.st32(v + 4, g.ld32(v + 4) + 8);
    };
    pushBack(used, taken, false);
    // erase the span from the free vector
    const uint32_t freeEnd = g.ld32(free + 4);
    if (span + 8 != freeEnd)
    {
        for (int32_t n = static_cast<int32_t>(freeEnd - (span + 8)) >> 3, k = 0; k < n; ++k)
        {
            const uint64_t moved = g.ld64(span + 8 + 8 * k);
            g.st64(span + 8 * k, moved);
            setReg64(ctx, copyReg, moved);
        }
    }
    g.st32(free + 4, g.ld32(free + 4) - 8);
    if (g.ld32(rest + 4) != g.ld32(rest + 0))
        pushBack(free, rest, true);
    g.st32(heap + 0x18, g.ld32(heap + 0x18) + size);
    // sorts vector v
    auto sortPairs = [&](uint32_t v) {
        const uint32_t begin = g.ld32(v + 0), end = g.ld32(v + 4);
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
    sortPairs(free);
    sortPairs(used);
    ret(ctx, g.ld32(taken));
}
