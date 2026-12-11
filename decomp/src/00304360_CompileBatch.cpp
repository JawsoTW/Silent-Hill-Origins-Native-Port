// 0x304360 CompileBatch (batch): checks it (0x80000016 for none, 0x34 without +0, 0x24 when the current slot +0x28 is out of range
// or empty; reported with 0x24A068({1, 0x24A120(code)}) and 0); no slots: +0 = 0 and returns batch; sizes the buffer (+0x20, room +0x24)
// from the slot limit and 0x303470 / 0x3039A8 / 0x3039E8 (growing it with 0x303520), lays the batch out again (0x304120 gives the new
// one), moves the slots' 12-byte entries to the buffer end and packs their word blocks after the slot table, finishes (0x306178, 0x303520
// to the used size), then for each slot, last first: first reference runs the object's +8 hook, then its +0x10 hook(slot); then each +0x18
// hook(slot, batch); on a failure releases what was taken (+0x14 hooks, +0xC when the count +0x3C drops to 0), restores the layout
// (CopyBatchList(batch, batch)) and returns 0; else +0 = 0 and returns the new batch
#include "decomp_d.h"

PS2X_DECOMP(0x304360, CompileBatch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), gp = reg(ctx, 28);
    uint32_t batch = arg(ctx, 0);
    const uint32_t kEnd = 0x6B3D54u;
    const auto limit = [&] { return g.ld32(g.ld32(0x6B4190u) + 0x730FC8u + 0x38); };
    const auto error = [&](uint32_t code) {
        g.st32(sp, 1);
        g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp});
        ret(ctx, 0);
    };

    if (batch == 0)
        return error(0x80000016u);
    if (g.ld32(batch) == 0)
        return error(0x34);
    if (g.ld32(batch + 4) == 0)
    {
        g.st32(batch, 0);
        ret(ctx, batch);
        return;
    }
    const uint32_t current = g.ld32(batch + 0x28);
    if (!(current < g.ld32(batch + 4)) || g.ld32(g.ld32(batch + 8) + current * 0x28) == 0)
        return error(0x24);

    // the size it needs
    const uint32_t per = jal(rdram, ctx, runtime, 0x303470u, {batch});
    const uint32_t lim = limit();
    uint32_t size = lim * 0xB4;
    setReg(ctx, 5, 0xB4);
    uint32_t need = lim * 0xC + jal(rdram, ctx, runtime, 0x3039A8u, {batch});
    const uint32_t count = g.ld32(batch + 4), words = count * per;
    need += count * 0x14 + words * 0x24 + words * 16;
    setReg(ctx, 5, per);
    setReg(ctx, 6, words * 0x24);
    need += jal(rdram, ctx, runtime, 0x3039E8u, {batch});
    if (size < need)
        size = need;
    if (g.ld32(batch + 0x24) < size)
    {
        if (jal(rdram, ctx, runtime, 0x303520u, {batch, size}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(kEnd, 0);
    g.st32(gp - 0x7320, g.ld32(batch + 0x20) + size);
    batch = jal(rdram, ctx, runtime, 0x304120u, {batch});
    if (batch == 0)
    {
        ret(ctx, 0);
        return;
    }

    // the slots' 12-byte entries go to the end of the buffer, last first
    const uint32_t n = g.ld32(batch + 4), lim2 = limit();
    const uint32_t slots = g.ld32(batch + 8);
    uint32_t blocks = slots + lim2 * 0x28;
    uint32_t from = blocks + lim2 * 0x80 + n * 0xC - 0xC;
    uint32_t to = g.ld32(batch + 0x20) + size - 0xC;
    setReg(ctx, 7, slots);
    setReg(ctx, 8, 0x28);
    for (int32_t i = static_cast<int32_t>(n) - 1; i >= 0; i--, from -= 0xC, to -= 0xC)
    {
        const uint64_t w = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, w);
        g.st32(to + 8, z);
        g.st32(g.ld32(batch + 8) + static_cast<uint32_t>(i) * 0x28 + 0x1C, to);
    }
    const uint32_t entries = from; // just before the first one

    // pack each slot's words after the slot table
    uint32_t packed = g.ld32(batch + 8) + g.ld32(batch + 4) * 0x28, total = 0;
    for (uint32_t i = 0; i < g.ld32(batch + 4); i++, blocks += 0x80)
    {
        const uint32_t slot = g.ld32(batch + 8) + i * 0x28;
        const uint32_t k = g.ld32(slot + 4);
        if (k == 0)
            g.st32(slot + 8, 0);
        else
        {
            jal(rdram, ctx, runtime, 0x1D7F70u, {packed, blocks, k << 2});
            g.st32(g.ld32(batch + 8) + i * 0x28 + 8, packed);
        }
        const uint32_t used = g.ld32(g.ld32(batch + 8) + i * 0x28 + 4);
        total += used;
        packed += used * 4;
    }
    g.st32(gp - 0x7320, entries);
    g.st32(kEnd, blocks + total * 4);
    if (jal(rdram, ctx, runtime, 0x306178u, {batch}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const auto undo = [&] {
        jal(rdram, ctx, runtime, 0x303698u, {batch, batch});
        ret(ctx, 0);
    };
    if (jal(rdram, ctx, runtime, 0x303520u, {batch, g.ld32(kEnd) - g.ld32(batch + 0x20)}) == 0)
        return undo();
    for (uint32_t i = 0; i < g.ld32(batch + 4); i++)
        g.st32(g.ld32(batch + 8) + i * 0x28 + 0x1C, 0);

    // take each slot's object (last first): +8 on its first reference, then +0x10(slot)
    uint32_t keep = 0; // how many slots (from the end) hold a reference when something fails
    bool failed = false;
    for (int32_t i = static_cast<int32_t>(g.ld32(batch + 4)) - 1; i >= 0; i--)
    {
        const uint32_t slot = g.ld32(batch + 8) + static_cast<uint32_t>(i) * 0x28;
        const uint32_t obj = g.ld32(slot);
        const uint32_t refs = g.ld32(obj + 0x3C);
        g.st32(obj + 0x3C, refs + 1);
        bool ok = true;
        if (refs == 0 && g.ld32(obj + 8) != 0)
            ok = jal(rdram, ctx, runtime, g.ld32(obj + 8), {obj}) != 0;
        if (ok && g.ld32(obj + 0x10) != 0)
        {
            if (jal(rdram, ctx, runtime, g.ld32(obj + 0x10), {slot}) == 0)
            {
                // drop this reference again
                g.st32(obj + 0x3C, g.ld32(obj + 0x3C) - 1);
                if (g.ld32(obj + 0x3C) == 0 && g.ld32(obj + 0xC) != 0)
                    jal(rdram, ctx, runtime, g.ld32(obj + 0xC), {obj});
                ok = false;
            }
        }
        if (!ok)
        {
            keep = g.ld32(batch + 4) - (static_cast<uint32_t>(i) + 1);
            failed = true;
            break;
        }
    }
    if (!failed)
    {
        // then +0x18(slot, batch), last first
        for (int32_t i = static_cast<int32_t>(g.ld32(batch + 4)) - 1; i >= 0; i--)
        {
            const uint32_t slot = g.ld32(batch + 8) + static_cast<uint32_t>(i) * 0x28;
            const uint32_t hook = g.ld32(g.ld32(slot) + 0x18);
            if (hook != 0 && jal(rdram, ctx, runtime, hook, {slot, batch}) == 0)
            {
                keep = g.ld32(batch + 4);
                failed = true;
                break;
            }
        }
    }
    if (!failed)
    {
        g.st32(batch, 0);
        ret(ctx, batch);
        return;
    }

    // release the references taken: +0x14(slot), then +0xC(obj) when the count drops to 0
    for (uint32_t i = g.ld32(batch + 4) - keep; i < g.ld32(batch + 4); i++)
    {
        const uint32_t slot = g.ld32(batch + 8) + i * 0x28;
        const uint32_t obj = g.ld32(slot);
        if (g.ld32(obj + 0x14) != 0)
        {
            setReg(ctx, 4, slot);
            jal(rdram, ctx, runtime, g.ld32(obj + 0x14));
        }
        g.st32(obj + 0x3C, g.ld32(obj + 0x3C) - 1);
        if (g.ld32(obj + 0x3C) == 0 && g.ld32(obj + 0xC) != 0)
            jal(rdram, ctx, runtime, g.ld32(obj + 0xC), {obj});
    }
    undo();
}
