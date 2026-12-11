// 0x1EAC28 MergeDuplicates_1EAC28(set): packs the 0x44-byte items at *(+0x14) (count +0x10) so that an item equal
// (0x312364 = memcmp) to the one before it is dropped, and points each entry of the table *(+0x18) at its item's
// packed copy. When items were dropped the packed ones move to a fresh block from the allocator 0x24CB50() (its
// +0 = alloc(size, 0), +4 = free(block)): copied with 0x1D7F70, the table entries rebased and the old block freed.
// Returns the free's result, or the count when nothing was dropped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EAC28, MergeDuplicates_1EAC28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x90);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t offs[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    g.st32(g.ld32(set + 0x18u), g.ld32(set + 0x14u));
    setReg(ctx, 4, g.ld32(set + 0x18u));
    uint32_t kept = 0, last = 0;
    for (uint32_t i = 1; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(set + 0x10u)); ++i)
    {
        const uint32_t items = g.ld32(set + 0x14u), at = i * 0x44u;
        if (call(rdram, ctx, runtime, 0x312364u, {items + at, items + last, 0x44u}) != 0)
        {
            last += 0x44u;
            ++kept;
            const uint32_t base = g.ld32(set + 0x14u);
            uint32_t src = at + base, dst = last + base;
            uint64_t r[4] = {};
            for (uint32_t half = 0; half < 2; ++half, src += 0x20u, dst += 0x20u)
            {
                for (uint32_t k = 0; k < 4; ++k)
                    r[k] = g.ld64(src + k * 8u);
                for (uint32_t k = 0; k < 4; ++k)
                    g.st64(dst + k * 8u, r[k]);
            }
            g.st32(dst, g.ld32(src));
            for (uint32_t k = 0; k < 4; ++k)
                setReg64(ctx, 7 + static_cast<int>(k), r[k]); // a3, t0-t2 as the copy leaves them
        }
        const uint32_t entry = (i << 2) + g.ld32(set + 0x18u);
        g.st32(entry, g.ld32(set + 0x14u) + last);
        setReg(ctx, 4, entry);
        setReg(ctx, 5, i + 1u);
        setReg(ctx, 6, i << 2);
    }
    const uint32_t count = g.ld32(set + 0x10u);
    if (count == kept + 1u)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t old = g.ld32(set + 0x14u), size = (kept + 1u) * 0x44u;
    const uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t fresh = call(rdram, ctx, runtime, g.ld32(heap), {size, 0});
    g.st32(set + 0x14u, fresh);
    call(rdram, ctx, runtime, 0x1D7F70u, {fresh, old, size});
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(set + 0x10u)); ++i)
    {
        const uint32_t table = g.ld32(set + 0x18u);
        const uint32_t entry = (i << 2) + table;
        const uint32_t moved = g.ld32(set + 0x14u) + (g.ld32(entry) - old);
        g.st32(entry, moved);
        setReg(ctx, 4, moved);
        setReg(ctx, 5, table);
    }
    const uint32_t heap2 = call(rdram, ctx, runtime, 0x24CB50u, {});
    call(rdram, ctx, runtime, g.ld32(heap2 + 4u), {old});
    retVoid(ctx);
}
