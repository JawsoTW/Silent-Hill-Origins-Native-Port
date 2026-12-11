// 0x120B98 LoadBlendTable_120B98(obj, name): finds the resource (FindByKey16_2018F0 (0x2018F0)(name, &kind, 0,
// &extra)); when its kind is the string at 0x68BE20 (strcmp_31287C (0x31287C)), builds the blend table +0xC70
// (func_2023C0 (0x2023C0)(0x2C, 2), ClearSix_RetObj_105568 (0x105568)) from its rows (+0x18: count, then rows of 0x20
// bytes:
// two animation names, a group key, two floats, the rest). The groups are runs of rows with the same key; the table
// gets
// their number (InitTable_105588 (0x105588)(table, groups, frame + 0x10, obj), +0xEC kept on the stack) and, for each
// group, its size (SetBuffer_1055F0 (0x1055F0)) and one item per row (AddItem_105650 (0x105650)(table, &anims[from],
// &anims[to], row + 0x14, from, the answers of methods 0x1E8 / 0x1F0 of the vtable +0x34) with the row's two floats;
// the
// animations are found by name (CallFindIndex16_101A20 (0x101A20)), a missing from being 0 and a missing to 1), then
// AdvanceField10By12_105820 (0x105820). Ends with ClearFields28And10_105838 (0x105838)(table), whose answer it
// returns.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x120B98, LoadBlendTable_120B98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t kind = frame.at(0), anims = frame.at(8), answer1 = frame.at(0xC), answer2 = frame.at(0x10);
    const uint32_t groupAt = frame.at(0x14);
    const uint32_t res = call(rdram, ctx, runtime, 0x2018F0u, {name, kind, 0, frame.at(4)});
    if (res == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t differs = call(rdram, ctx, runtime, 0x31287Cu, {0x68BE20u, g.ld32(kind)});
    if (differs != 0)
    {
        ret(ctx, differs);
        return;
    }
    const uint32_t rows = g.ld32(res + 0x18);
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x2C, 2});
    g.st32(obj + 0xC70, call(rdram, ctx, runtime, 0x105568u, {mem}));
    // the groups: runs of rows with the same key (+8)
    uint32_t groups = 0;
    {
        const int32_t n = static_cast<int32_t>(g.ld32(rows));
        uint32_t last = 0xFFFFFFFFu;
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t key = g.ld32(g.ld32(rows + 4) + 8 + 0x20 * i);
            if (key != last)
            {
                last = key;
                ++groups;
            }
        }
    }
    g.st32(anims, g.ld32(obj + 0xEC));
    call(rdram, ctx, runtime, 0x105588u, {g.ld32(obj + 0xC70), groups, g.ld32(obj + 0x40) + 0x10, obj});
    const uint32_t vtableA = g.ld32(obj + 0x34);
    const int32_t deltaA = static_cast<int16_t>(g.ld16(vtableA + 0x1E8));
    const uint32_t methodA = g.ld32(vtableA + 0x1EC);
    setReg(ctx, 3, vtableA);
    setReg(ctx, 2, methodA);
    call(rdram, ctx, runtime, methodA, {obj + deltaA});
    g.st32(answer1, reg(ctx, 2));
    const uint32_t vtableB = g.ld32(obj + 0x34);
    const int32_t deltaB = static_cast<int16_t>(g.ld16(vtableB + 0x1F0));
    const uint32_t methodB = g.ld32(vtableB + 0x1F4);
    setReg(ctx, 3, vtableB);
    setReg(ctx, 2, methodB);
    call(rdram, ctx, runtime, methodB, {obj + deltaB});
    g.st32(answer2, reg(ctx, 2));
    int32_t row = 0; // the next row
    for (uint32_t group = 0; group < groups;)
    {
        g.st32(groupAt, ++group);
        const uint32_t base = g.ld32(rows + 4);
        const int32_t n = static_cast<int32_t>(g.ld32(rows));
        const uint32_t key = g.ld32(base + 0x20 * row + 8);
        int32_t end = row;
        if (row < n)
        {
            end = row + 1;
            while (end < n && g.ld32(base + 0x20 * end + 8) == key)
                ++end;
        }
        const int32_t size = end - row;
        setReg(ctx, 6, key);
        setReg(ctx, 7, static_cast<uint32_t>(n));
        call(rdram, ctx, runtime, 0x1055F0u, {g.ld32(obj + 0xC70), static_cast<uint32_t>(size)});
        for (int32_t k = 0; k < size; ++k, ++row)
        {
            const int32_t from = static_cast<int32_t>(
                call(rdram, ctx, runtime, 0x101A20u, {obj, g.ld32(g.ld32(rows + 4) + 0x20 * row)}));
            const int32_t to = static_cast<int32_t>(
                call(rdram, ctx, runtime, 0x101A20u, {obj, g.ld32(g.ld32(rows + 4) + 0x20 * row + 4)}));
            const uint32_t fromIndex = from >= 0 ? static_cast<uint32_t>(from) : 0u;
            const uint32_t toIndex = to >= 0 ? static_cast<uint32_t>(to) : 1u;
            const uint32_t r = g.ld32(rows + 4) + 0x20 * row;
            const uint32_t list = g.ld32(g.ld32(anims) + 8);
            ctx->f[12] = g.ldf(r + 0xC);
            ctx->f[13] = g.ldf(r + 0x10);
            call(rdram, ctx, runtime, 0x105650u,
                 {g.ld32(obj + 0xC70), list + (fromIndex << 6), list + (toIndex << 6), r + 0x14, fromIndex,
                  g.ld32(answer1), g.ld32(answer2)});
        }
        call(rdram, ctx, runtime, 0x105820u, {g.ld32(obj + 0xC70)});
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x105838u, {g.ld32(obj + 0xC70)})), retVoid(ctx));
}
