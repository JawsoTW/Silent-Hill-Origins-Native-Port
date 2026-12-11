// 0x1242C0 Start_1242C0(obj): the AI at obj + 0x320: when func_1A06E8 (0x1A06E8)(ai) gives a plan: func_123820
// (0x123820)(obj, the current goal, 0, 0, 0), the four func_19FF28 (0x19FF28)(ai, obj + 0xD2C/D34/D3C/D44, 0), the
// three
// func_1A00B8 (0x1A00B8)(ai, obj + 0xD4C/D54/D5C) with ai->+0x810, 0.0f, 0.0f, the three times moved along as in
// Think_123B78, and +0xC7C = (func_317358 (0x317358)(func_1A0860 (0x1A0860)(ai), 0x68BE58, 7) == 0); then a pending
// +0x1450 is handled with func_126EB8 (0x126EB8)(obj, +0x1454) and cleared; returns the plan
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1242C0, Start_1242C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t ai = obj + 0x320;
    const uint32_t plan = call(rdram, ctx, runtime, 0x1A06E8u, {ai});
    if (plan != 0)
    {
        call(rdram, ctx, runtime, 0x123820u, {obj, g.ld32(g.ld32(ai + 0x848) + g.ld32(ai + 0x80C) * 4), 0, 0, 0});
        const uint32_t slots[] = {0xD2Cu, 0xD34u, 0xD3Cu, 0xD44u};
        for (const uint32_t off : slots)
            call(rdram, ctx, runtime, 0x19FF28u, {ai, obj + off, 0});
        ctx->f[12] = g.ldf(ai + 0x810);
        call(rdram, ctx, runtime, 0x1A00B8u, {ai, obj + 0xD4C});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x1A00B8u, {ai, obj + 0xD54});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x1A00B8u, {ai, obj + 0xD5C});
        call(rdram, ctx, runtime, 0x102530u, {obj});
        ctx->f[1] = g.ldf(ai + 0x81C);
        g.stf(ai + 0x81C, ctx->f[0]);
        g.stf(ai + 0x820, ctx->f[1]);
        call(rdram, ctx, runtime, 0x102540u, {obj});
        ctx->f[1] = g.ldf(ai + 0x828);
        g.stf(ai + 0x828, ctx->f[0]);
        g.stf(ai + 0x82C, ctx->f[1]);
        call(rdram, ctx, runtime, 0x102578u, {obj});
        g.stf(ai + 0x824, ctx->f[0]);
        const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {ai});
        g.st32(obj + 0xC7C, call(rdram, ctx, runtime, 0x317358u, {name, 0x68BE58u, 7}) == 0 ? 1u : 0u);
    }
    if (g.ld32(obj + 0x1450) != 0)
    {
        call(rdram, ctx, runtime, 0x126EB8u, {obj, g.ld32(obj + 0x1454)});
        g.st32(obj + 0x1450, 0);
    }
    ret(ctx, plan);
}
