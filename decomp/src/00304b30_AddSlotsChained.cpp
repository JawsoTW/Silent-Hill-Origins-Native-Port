// 0x304B30 AddSlotsChained (list, &first, item, ...): adds the 0-ended items (a2, then a3 / t0-t3 saved as 64-bit varargs at +0xF8)
// to list as new 0x28-byte slots after its +4 used ones (list->+8): each with 0x303A88(list, slot, item) and, from the second on, chained to
// the one before (0x304D90(list, 0x304258(previous, 0), 0x304290(slot))); when all go in: *first = the old count (if &first) and returns
// list; when one fails it is released (0x248BE0(slot, list) when the chaining failed) along with the ones already added, newest first,
// and returns 0; 0 with no items; error 0x80000016 (no list), 0x34 (no list->+0), 0x2A (more than the limit at [gp-0x6EE0] + 0x731000):
// 0x24A068({1, 0x24A120(code)}) and 0
#include "decomp_d.h"

PS2X_DECOMP(0x304B30, AddSlotsChained, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x120);
    const uint32_t sp = reg(ctx, 29), list = arg(ctx, 0), first = arg(ctx, 1), item0 = arg(ctx, 2);
    const uint32_t varargs = sp + 0xF8;
    for (int i = 0; i < 5; ++i)
        g.st64(varargs + 8 * i, reg64(ctx, 7 + i));
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0xE8 + 4 * i, ctx->f[12 + 2 * i]);

    // the error report: 0x24A068({1, 0x24A120(code)})
    const auto error = [&](uint32_t code) {
        g.st32(sp, 1);
        g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp});
        ret(ctx, 0);
    };
    // item k: a2 for 0, else the low word of vararg k - 1
    const auto item = [&](uint32_t k) { return k == 0 ? item0 : g.ld32(varargs + (k - 1) * 8); };

    if (list == 0)
        return error(0x80000016u);
    if (g.ld32(list) == 0)
        return error(0x34);

    uint32_t count = 0;
    if (item0 != 0)
        while (item(++count) != 0)
        {
        }
    if (count == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t used = g.ld32(list + 4);
    if (g.ld32(g.ld32(reg(ctx, 28) - 0x6EE0) + 0x730FC8u + 0x38) < used + count)
        return error(0x2A);

    // add them, chaining each to the one before
    setReg(ctx, 7, varargs); // left in a3
    uint32_t added = 0, previous = 0;
    for (uint32_t it; (it = item(added)) != 0; added++)
    {
        const uint32_t slot = g.ld32(list + 8) + (used + added) * 0x28;
        jal(rdram, ctx, runtime, 0x303A88u, {list, slot, it});
        if (reg64(ctx, 2) == 0)
            break;
        if (previous != 0)
        {
            const uint32_t from = jal(rdram, ctx, runtime, 0x304258u, {previous, 0});
            const uint32_t to = jal(rdram, ctx, runtime, 0x304290u, {slot});
            jal(rdram, ctx, runtime, 0x304D90u, {list, from, to});
            if (reg64(ctx, 2) == 0)
            {
                jal(rdram, ctx, runtime, 0x248BE0u, {slot, list});
                break;
            }
        }
        previous = slot;
    }
    if (added == count) // (the game checks only the count, also after a failure)
    {
        if (first != 0)
            g.st32(first, used);
        ret(ctx, list);
        return;
    }

    // release the ones already added, newest first
    for (uint32_t k = added; k-- != 0;)
        jal(rdram, ctx, runtime, 0x248BE0u, {g.ld32(list + 8) + (used + k) * 0x28, list});
    ret(ctx, 0);
}
