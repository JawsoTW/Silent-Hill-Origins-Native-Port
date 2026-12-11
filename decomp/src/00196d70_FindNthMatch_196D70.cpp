// 0x196D70 FindNthMatch_196D70(table, n): goes through the table {count, entries +4} and asks the RenderWare hook at
// 0x7310B0 (engine +0x24) about each entry's name +0x14 as hook(0x699B68, name); the n-th entry (from 0) it answers
// 0 for gives the result: that entry's +0x18 (0 for a null entry). 0 when there are not that many.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196D70, FindNthMatch_196D70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    if (g.ld32(table) == 0)
        return ret(ctx, 0u);
    uint64_t seen = 0;
    for (uint64_t i = 0; i < sext(g.ld32(table)); ++i)
    {
        const uint32_t entry = g.ld32(g.ld32(table + 4) + static_cast<uint32_t>(i) * 4);
        setReg(ctx, 4, 0x699B68u);
        setReg(ctx, 5, g.ld32(entry + 0x14));
        call(rdram, ctx, runtime, g.ld32(0x7310B0u));
        if (reg64(ctx, 2) != 0)
            continue;
        if (seen++ == n)
            return ret(ctx, entry != 0 ? g.ld32(entry + 0x18) : 0u);
    }
    ret(ctx, 0u);
}
