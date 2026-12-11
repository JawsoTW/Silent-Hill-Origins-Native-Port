// 0x1DBB50 Animate_1DBB50(f12 = t): for the current set (0x1DCC38, nothing without one) every entry of the list
// picked by +0x34 among the lists at +0x18 (count +4) and then of the one picked by +0x30 among the lists at +0xC
// (count +0) gets 0x276498(entry) with f12 = t; empty entries are skipped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DBB50, Animate_1DBB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float t = ctx->f[12];
    const uint32_t set = call(rdram, ctx, runtime, 0x1DCC38u, {});
    if (set == 0)
    {
        retVoid(ctx);
        return;
    }
    auto run = [&](uint32_t countAt, uint32_t lists, uint32_t pickAt)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(set + countAt));
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t list = g.ld32(set + lists + (g.ld32(set + pickAt) << 2));
            setReg(ctx, 3, list);
            const uint32_t e = g.ld32(list + (static_cast<uint32_t>(i) << 2));
            if (e != 0)
            {
                ctx->f[12] = t;
                call(rdram, ctx, runtime, 0x276498u, {e});
            }
            setReg(ctx, 2, i + 1 < n ? 1u : 0u);
        }
    };
    run(4u, 0x18u, 0x34u);
    run(0u, 0xCu, 0x30u);
    retVoid(ctx);
}
