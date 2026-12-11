// 0x196C70 FormatNth_196C70(list, name, n): finds the n-th entry (from 0) of list {count, entries} whose +0x14 the
// engine's compare function (the pointer at 0x7310B0, called with the pattern 0x699B58) accepts (returns 0), and
// returns func_200E38 (0x200E38)(that entry or 0, 0x699B58, name). Returns 0 without a name.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196C70, FormatNth_196C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), name = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6); // compared as the whole register
    const Frame frame(ctx, 0xA0);
    if (name == 0)
        return ret(ctx, 0u);
    uint32_t found = 0;
    uint64_t matches = 0;
    for (uint32_t i = 0; i < g.ld32(list); ++i)
    {
        const uint32_t entry = g.ld32(g.ld32(list + 4) + i * 4);
        setReg(ctx, 4, 0x699B58u);
        setReg(ctx, 5, g.ld32(entry + 0x14));
        if (call(rdram, ctx, runtime, g.ld32(0x7310B0u)) != 0)
            continue;
        if (matches++ == n)
        {
            found = entry;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x200E38u, {found, 0x699B58u, name});
    retVoid(ctx);
}
