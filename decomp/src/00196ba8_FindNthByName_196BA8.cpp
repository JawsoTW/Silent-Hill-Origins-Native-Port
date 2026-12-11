// 0x196BA8 FindNthByName_196BA8(table, name, n): table {count, entries}: returns the n-th entry (from 0) whose name
// (+0x14) equals name by the string compare hook at the word 0x7310B0 (0 = equal), or 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196BA8, FindNthByName_196BA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5), n = reg64(ctx, 6);
    if (g.ld32(table) == 0)
        return ret(ctx, 0);
    uint64_t matches = 0;
    for (uint32_t i = 0; i < g.ld32(table); ++i)
    {
        const uint32_t entry = g.ld32(g.ld32(table + 4) + (i << 2));
        const uint32_t compare = g.ld32(0x7310B0u);
        setReg(ctx, 2, compare);
        setReg64(ctx, 4, name);
        setReg(ctx, 5, g.ld32(entry + 0x14));
        call(rdram, ctx, runtime, compare);
        if (reg64(ctx, 2) == 0)
        {
            if (matches == n)
                return ret(ctx, entry);
            ++matches;
        }
    }
    ret(ctx, 0);
}
