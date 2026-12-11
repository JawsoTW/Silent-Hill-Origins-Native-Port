// 0x13EFC0 OnMessage_13EFC0(obj, msg): func_1019C0 (0x1019C0)(obj, msg); then over the records of msg
// (func_1FC700 (0x1FC700) with *0x701A68, stepped with func_1FC320 (0x1FC320)), each record of kind 1 refits the
// bounds
// when +0x380 is set: the centre of the box func_1DE530 (0x1DE530)(+0xC4) goes to +0x384, +0x390 (y = the bottom) and
// (+0x330)->+0x30, and with a world *0x338BC4 and a shape +0x32C->+0x24 the collision is rebuilt as in
// FitBounds_13F230. Returns the last record cursor (0 with none).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13EFC0, OnMessage_13EFC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), lo = frame.at(0x10), hi = frame.at(0x20);
    const float half = 0.5f;
    call(rdram, ctx, runtime, 0x1019C0u, {obj, msg});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, msg, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 1 && g.ld32(obj + 0x380) != 0)
        {
            const uint32_t world = g.ld32(0x338BC4u);
            call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
            ctx->f[4] = g.ldf(lo + 4);
            ctx->f[2] = FPU_ADD_S(g.ldf(lo + 0), g.ldf(hi + 0));
            ctx->f[1] = FPU_ADD_S(ctx->f[4], g.ldf(hi + 4));
            ctx->f[0] = FPU_ADD_S(g.ldf(lo + 8), g.ldf(hi + 8));
            ctx->f[3] = g.ldf(hi + 8);
            ctx->f[2] = FPU_MUL_S(ctx->f[2], half);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], half);
            g.stf(obj + 0x384, ctx->f[2]);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], half);
            g.stf(obj + 0x388, ctx->f[1]);
            g.stf(obj + 0x38C, ctx->f[0]);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(obj + 0x390 + i, g.ld32(obj + 0x384 + i));
            const uint32_t node = g.ld32(obj + 0x330);
            g.stf(obj + 0x394, ctx->f[4]);
            g.st32(obj + 0x39C, 0);
            g.st32(obj + 0x3A0, 0);
            g.st32(obj + 0x3A4, 0);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(node + 0x30 + i, g.ld32(obj + 0x384 + i));
            const uint32_t shape = g.ld32(g.ld32(obj + 0x32C) + 0x24);
            if (world != 0 && shape != 0)
            {
                call(rdram, ctx, runtime, 0x199448u, {world, g.ld32(obj + 0x32C)});
                call(rdram, ctx, runtime, 0x199028u, {world, g.ld32(obj + 0x32C)});
                call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x328), 0});
                call(rdram, ctx, runtime, 0x1995B0u, {world, shape, g.ld32(obj + 0x32C), 0xFFFFFFFFu, 1});
                call(rdram, ctx, runtime, 0x198C60u, {world, g.ld32(obj + 0x32C), obj + 0x44});
            }
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        setReg(ctx, 4, 1); // a0: set in the loop branch's delay slot
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
