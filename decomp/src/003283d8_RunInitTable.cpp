// 0x3283D8 RunInitTable (which, arg): runs the entries of a start-up table (the 0x20 at 0x72FB48 when which is not 0, else the table and
// count at 0x6885B0 / 0x6885B4): for each 16-byte entry with a function (+0) it is called as fn(arg, entry->+4) with gp
// set to the entry's own gp (+8); returns the last gp used and restores its own
#include "decomp_d.h"

PS2X_DECOMP(0x3283D8, RunInitTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t arg64 = reg64(ctx, 5), myGp = reg64(ctx, 28);
    uint32_t table;
    uint64_t count;
    if (reg64(ctx, 4) != 0)
    {
        table = 0x72FB48u;
        count = 0x20;
    }
    else
    {
        table = g.ld32(0x6885B0u);
        count = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x6885B4u))));
    }
    if (static_cast<int32_t>(static_cast<uint32_t>(count)) > 0)
    {
        for (uint32_t e = table; count != 0; count--, e += 0x10)
        {
            const uint32_t fn = g.ld32(e);
            if (fn == 0)
                continue;
            setReg(ctx, 28, g.ld32(e + 8));
            setReg(ctx, 6, fn);
            setReg64(ctx, 4, arg64);
            setReg(ctx, 5, g.ld32(e + 4));
            jal(rdram, ctx, runtime, fn);
        }
    }
    setReg64(ctx, 2, reg64(ctx, 28));
    setReg64(ctx, 28, myGp);
    retVoid(ctx);
}
