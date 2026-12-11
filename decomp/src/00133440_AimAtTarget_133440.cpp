// 0x133440 AimAtTarget_133440(obj): func_126438 (0x126438)(obj); with a target (*0x6B4250, less 0x40), the flat
// direction from obj (func_13C330 (0x13C330)) to it (func_13C308 (0x13C308)) is made unit length (sqrt of func_1190B0
// (0x1190B0), left as is when 0) and stored at +0x1880 and +0x1890, +0x18D0 = 1 and +0x1B78 = target +0x2D28. Then,
// when
// the world's (*0x338B2C) current event +0x6C is of kind 2 / 10 (+0x50 / +0x54), func_18F138 (0x18F138)(world,
// &event).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x133440, AimAtTarget_133440, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t event = frame.at(0);
    call(rdram, ctx, runtime, 0x126438u, {obj});
    const uint32_t head = g.ld32(0x6B4250u);
    const uint32_t target = head != 0 ? head - 0x40 : 0;
    if (target != 0)
    {
        const uint32_t dir = obj + 0x1880;
        call(rdram, ctx, runtime, 0x13C308u, {target + 0x40, dir});
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {obj});
        ctx->f[0] = FPU_SUB_S(g.ldf(dir + 0), g.ldf(at + 0));
        g.stf(dir + 0, ctx->f[0]);
        ctx->f[1] = g.ldf(at + 4);
        ctx->f[0] = g.ldf(dir + 4);
        ctx->f[2] = g.ldf(dir + 8);
        ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
        g.stf(dir + 4, ctx->f[0]);
        ctx->f[1] = g.ldf(at + 8);
        ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[1]);
        g.stf(dir + 8, ctx->f[2]);
        g.st32(obj + 0x1884, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        ctx->f[0] = 0.0f;
        ctx->f[3] = ctx->f[1];
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
        {
            ctx->f[0] = 1.0f;
            ctx->f[3] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
        }
        ctx->f[0] = FPU_MUL_S(g.ldf(dir + 0), ctx->f[3]);
        ctx->f[1] = FPU_MUL_S(g.ldf(dir + 4), ctx->f[3]);
        ctx->f[2] = FPU_MUL_S(g.ldf(dir + 8), ctx->f[3]);
        g.stf(dir + 0, ctx->f[0]);
        g.stf(dir + 4, ctx->f[1]);
        g.stf(dir + 8, ctx->f[2]);
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(obj + 0x1890 + i, g.ld32(dir + i));
        g.st32(obj + 0x18D0, 1);
        g.st32(obj + 0x1B78, g.ld32(target + 0x2D28));
    }
    const uint32_t world = g.ld32(0x338B2Cu);
    const uint32_t current = g.ld32(world + 0x6C);
    g.st32(event, current);
    setReg(ctx, 4, world);
    setReg(ctx, 5, current);
    if (current == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    if (g.ld32(current + 0x50) != 2)
    {
        ret(ctx, 2);
        return;
    }
    if (g.ld32(current + 0x54) != 0xA)
    {
        ret(ctx, 0xA);
        return;
    }
    call(rdram, ctx, runtime, 0x18F138u, {world, event});
    retVoid(ctx);
}
