// 0x1368A8 UpdateHoldState_1368A8(obj, f12 dt): the state +0x1BB0: 0 = waits for func_1366F0 (0x1366F0)(obj),
// then state 1 with a 0.35 s timer (+0x1BB4); 1 = restarts the timer while func_1366F0 says yes, else counts it down;
// at 0 the world *0x338B2C (with +0xE4 and a +0x6C that is not func_191330 (0x191330)) starts func_19FF28
// (0x19FF28)(+0x320, +0x1BC8, 1) and goes to state 2, otherwise func_191380 (0x191380) and state 0; 2 = with +0x1BB8,
// func_191390 (0x191390), func_19FF28(.., 0) and state 0. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1368A8, UpdateHoldState_1368A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t state = g.ld32(obj + 0x1BB0);
    if (state == 1)
    {
        uint32_t v0 = call(rdram, ctx, runtime, 0x1366F0u, {obj});
        if (v0 != 0)
        {
            ctx->f[0] = asFloat(0x3EB33333u); // 0.35
            g.stf(obj + 0x1BB4, ctx->f[0]);
            ret(ctx, v0);
            return;
        }
        ctx->f[0] = g.ldf(obj + 0x1BB4);
        ctx->f[1] = 0.0f;
        ctx->f[0] = FPU_SUB_S(ctx->f[0], dt);
        g.stf(obj + 0x1BB4, ctx->f[0]);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], ctx->f[1])))
        {
            ret(ctx, v0);
            return;
        }
        g.stf(obj + 0x1BB4, ctx->f[1]);
        const uint32_t world = g.ld32(0x338B2Cu);
        if (g.ld32(world + 0xE4) != 0)
        {
            const uint32_t current = g.ld32(world + 0x6C);
            if (current != call(rdram, ctx, runtime, 0x191330u, {world}))
            {
                call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1BC8, 1});
                g.st32(obj + 0x1BB8, 0);
                g.st32(obj + 0x1BB0, 2);
                ret(ctx, 2);
                return;
            }
        }
        v0 = call(rdram, ctx, runtime, 0x191380u, {world});
        g.st32(obj + 0x1BB0, 0);
        ret(ctx, v0);
        return;
    }
    if (static_cast<int32_t>(state) >= 2)
    {
        if (state != 2)
        {
            ret(ctx, 2);
            return;
        }
        if (g.ld32(obj + 0x1BB8) == 0)
        {
            ret(ctx, 0x340000u);
            return;
        }
        call(rdram, ctx, runtime, 0x191390u, {g.ld32(0x338B2Cu)});
        const uint32_t v0 = call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1BC8, 0});
        g.st32(obj + 0x1BB0, 0);
        g.st32(obj + 0x1BB8, 0);
        ret(ctx, v0);
        return;
    }
    if (state != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x1366F0u, {obj});
    if (v0 != 0)
    {
        ctx->f[0] = asFloat(0x3EB33333u); // 0.35
        g.st32(obj + 0x1BB0, 1);
        g.stf(obj + 0x1BB4, ctx->f[0]);
    }
    ret(ctx, v0);
}
