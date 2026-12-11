// 0x12B1C8 Update_12B1C8(enemy): the effect of +0xC40 (its +0x54->+0x24) is updated with func_2AD0B8
// (0x2AD0B8)(.., 1); without +0x2D7C, func_13BBC0 (0x13BBC0)(body, +0x104, 1). With no time scale (+0xC1C == 0) it
// idles:
// func_126A20 (0x126A20)(body, 3), func_1242C0 (0x1242C0)(body, 0x68CA08), func_123480 (0x123480)(body, 1, 0) and
// UpdateMotion_101008 (0x101008)(body, 0). Otherwise func_188410 (0x188410)(enemy), a pending animation +0x2D24 is
// started once (func_101A20 (0x101A20), func_101A60 (0x101A60), +0x2D20), the body's method +0x74/+0x38 (+0x2C80)
// runs
// when the player's target is nearer than the two radii (func_125D68 (0x125D68)) together, and func_1269C0
// (0x1269C0)(body).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12B1C8, Update_12B1C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enemy = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t a = frame.at(0), b = frame.at(0x10), d = frame.at(0x20);
    const uint32_t holder = g.ld32(enemy + 0xC40);
    if (holder != 0)
    {
        const uint32_t part = g.ld32(holder + 0x54);
        const uint32_t fx = g.ld32(part + 0x24);
        if (fx != 0)
            call(rdram, ctx, runtime, 0x2AD0B8u, {fx, part, 1});
    }
    const uint32_t body = enemy + 0x40;
    if (g.ld32(enemy + 0x2D7C) == 0)
        call(rdram, ctx, runtime, 0x13BBC0u, {body, g.ld32(body + 0xC4), 1});
    const float zero = 0.0f;
    ctx->f[0] = g.ldf(enemy + 0xC1C);
    setReg(ctx, 5, 3); // a1: set in the branch's delay slot
    if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], zero)))
    {
        call(rdram, ctx, runtime, 0x126A20u, {body, 3});
        call(rdram, ctx, runtime, 0x1242C0u, {body, 0x68CA08u});
        ctx->f[12] = zero;
        call(rdram, ctx, runtime, 0x123480u, {body, 1});
        ctx->f[12] = zero;
        (static_cast<void>(call(rdram, ctx, runtime, 0x101008u, {body})), retVoid(ctx));
        return;
    }
    call(rdram, ctx, runtime, 0x188410u, {enemy});
    if (g.ld32(enemy + 0x2D20) == 0 && static_cast<int32_t>(g.ld32(enemy + 0x2D24)) >= 0)
    {
        const uint32_t anim = call(rdram, ctx, runtime, 0x101A20u, {body, g.ld32(enemy + 0x2D24)});
        g.st32(enemy + 0x2D20, call(rdram, ctx, runtime, 0x101A60u, {body, anim}));
    }
    const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t target = player != 0 ? g.ld32(player + 0x14) : 0;
    if (target != 0)
    {
        call(rdram, ctx, runtime, 0x125D68u, {target});
        float reach = ctx->f[0];
        call(rdram, ctx, runtime, 0x125D68u, {body});
        const float reach2 = ctx->f[0];
        uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {target});
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(a + i, g.ld32(pos + i));
        setReg(ctx, 5, g.ld32(a + 8)); // a1: left by the copy
        pos = call(rdram, ctx, runtime, 0x13C330u, {body});
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(b + i, g.ld32(pos + i));
        ctx->f[1] = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
        ctx->f[2] = FPU_SUB_S(g.ldf(b + 4), g.ldf(a + 4));
        ctx->f[0] = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
        ctx->f[3] = g.ldf(a + 8);
        ctx->f[4] = g.ldf(a + 4);
        for (const uint32_t to : {frame.at(0x30), d})
        {
            g.stf(to + 0, ctx->f[1]);
            g.stf(to + 4, ctx->f[2]);
            g.stf(to + 8, ctx->f[0]);
        }
        // a3 / v0: left by the 64-bit copy
        setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(d + 4)) << 32 | g.ld32(d));
        setReg(ctx, 2, g.ld32(d + 8));
        ctx->f[0] = FPU_MUL_S(g.ldf(d + 0), g.ldf(d + 0));
        ctx->f[2] = FPU_MUL_S(g.ldf(d + 4), g.ldf(d + 4));
        ctx->f[1] = FPU_MUL_S(g.ldf(d + 8), g.ldf(d + 8));
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
        ctx->f[0] = FPU_SQRT_S(ctx->f[0]);
        reach = FPU_ADD_S(reach, reach2);
        setReg(ctx, 5, enemy + 0x2C80); // a1: set in the branch's delay slot
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], reach)))
        {
            const uint32_t vtable = g.ld32(body + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
            const uint32_t method = g.ld32(vtable + 0x3C);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {body + delta, enemy + 0x2C80});
        }
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1269C0u, {body})), retVoid(ctx));
}
