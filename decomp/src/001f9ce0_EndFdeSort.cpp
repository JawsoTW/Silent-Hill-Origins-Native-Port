// 0x1F9CE0 EndFdeSort(accu, count): libgcc's end_fde_sort (frame.c, the GCC 2.9x unwinder). accu is two fde vectors,
// linear {array +0, count +4} and erratic {array +8, count +0xC}; an fde's pc_begin is at +8. The linear count must
// be count, else abort 0x314EA8. fde_split 0x1FA958 moves the out-of-order fdes to erratic (the two counts must add
// up to the old one, else abort); erratic is heap-sorted here (inlined frame_heapsort: every index from the end
// down is sifted, not just the upper half), merged back by fde_merge 0x1F9BE0 and freed (0x315218). Returns the
// linear array. The order test is the signed difference of the pc_begins.
// When the second abort comes back (it never does in the game), the count used is t5 as the callee left it: the
// load of the erratic count is in a likely branch's delay slot.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9CE0, EndFdeSort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t accu = arg(ctx, 0), count = arg(ctx, 1);
    const uint32_t erratic = accu + 8u;
    const uint32_t oldCount = g.ld32(accu + 4u);
    if (oldCount != count)
        call(rdram, ctx, runtime, 0x314EA8u, {}); // abort
    call(rdram, ctx, runtime, 0x1FA958u, {accu, erratic}); // fde_split
    uint32_t n;
    if (g.ld32(accu + 4u) + g.ld32(accu + 0xCu) == oldCount)
        n = g.ld32(erratic + 4u);
    else
    {
        call(rdram, ctx, runtime, 0x314EA8u, {}); // abort
        n = reg(ctx, 13);
    }
    const uint32_t a = g.ld32(erratic);
    auto slot = [&](uint32_t i) { return a + i * 4u; };
    auto later = [&](uint32_t x, uint32_t y) { // fde x starts after fde y
        return static_cast<int32_t>(g.ld32(x + 8u) - g.ld32(y + 8u)) > 0;
    };
    auto swap = [&](uint32_t i, uint32_t j) {
        const uint32_t x = g.ld32(slot(i)), y = g.ld32(slot(j));
        g.st32(slot(i), y);
        g.st32(slot(j), x);
    };
    // frame_downheap: sift a[i] down the heap a[0..hi)
    auto downheap = [&](uint32_t i, uint32_t hi) {
        for (uint32_t j = 2u * i + 1u; j < hi; j = 2u * i + 1u)
        {
            const uint32_t left = g.ld32(slot(j));
            if (j + 1u < hi && later(g.ld32(slot(j + 1u)), left) && later(g.ld32(slot(j + 1u)), g.ld32(slot(i))))
            {
                swap(i, j + 1u);
                i = j + 1u;
                continue;
            }
            if (!later(left, g.ld32(slot(i))))
                break;
            swap(i, j);
            i = j;
        }
    };
    if (n != 0)
    {
        for (uint32_t m = n - 1u;; --m)
        {
            downheap(m, n);
            if (m == 0)
                break;
        }
        for (uint32_t hi = n - 1u; hi > 0; --hi)
        {
            swap(0, hi);
            downheap(0, hi);
        }
    }
    call(rdram, ctx, runtime, 0x1F9BE0u, {accu, erratic}); // fde_merge
    call(rdram, ctx, runtime, 0x315218u, {g.ld32(erratic)}); // free
    ret(ctx, g.ld32(accu));
}
