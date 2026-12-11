// 0x1DB948 ForEachItem276498_34(owner, t in f12): set = 0x1DCC38(owner, ...); if it is set, for each of its count
// (+0x4) slots i, the item at index i of the list chosen by its current index (+0x34) in the table at set+0x18 is
// passed to 0x276498(item, t) when it is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB948, ForEachItem276498_34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    call(rdram, ctx, runtime, 0x1DCC38u);
    const uint64_t set64 = reg64(ctx, 2);
    const uint32_t set = static_cast<uint32_t>(set64);
    if (set64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(set + 0x4u));
    if (count <= 0)
    {
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t list = g.ld32(set + 0x18u + (g.ld32(set + 0x34u) << 2));
        setReg(ctx, 3, list);
        const uint32_t item = g.ld32(list + (static_cast<uint32_t>(i) << 2));
        setReg(ctx, 4, item);
        if (item == 0)
            continue;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x276498u);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
