// 0x1DBCE8 Update_1DBCE8(_, dt f12): s = 0x1DCC38(); the set lists of s (count +4, list +0x18 + 4 * (+0x34); then
// count +0, list +0xC + 4 * (+0x30)) have each set item updated by 0x275930(item, dt).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DBCE8, Update_1DBCE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float dt = ctx->f[12];
    const uint32_t set = call(rdram, ctx, runtime, 0x1DCC38u, {});
    if (set == 0)
    {
        retVoid(ctx);
        return;
    }
    const struct { uint32_t count, lists, pick; } kSets[2] = {{4u, 0x18u, 0x34u}, {0u, 0xCu, 0x30u}};
    for (const auto &k : kSets)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(set + k.count));
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t list = g.ld32(set + k.lists + (g.ld32(set + k.pick) << 2));
            const uint32_t item = g.ld32((static_cast<uint32_t>(i) << 2) + list);
            setReg(ctx, 3, list);
            setReg(ctx, 4, item);
            if (item != 0)
            {
                ctx->f[12] = dt;
                call(rdram, ctx, runtime, 0x275930u, {item});
            }
            setReg(ctx, 2, i + 1 < n ? 1u : 0u);
        }
    }
    retVoid(ctx);
}
