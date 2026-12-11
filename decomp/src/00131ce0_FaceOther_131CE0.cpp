// 0x131CE0 FaceOther_131CE0(obj, other): func_126278 (0x126278)(obj, other); the unit direction (sqrt of
// func_1190B0 (0x1190B0), left as is when 0) from other (its method +4/+0x20) to obj (func_13C330 (0x13C330)) goes to
// +0x1B60. With the world's (*0x338B2C) current event (+0x6C) of kind 2 / 10 the other character (other - 0x84) gets
// state 2 at +0x2D80 (and +0x2D58 = 0.25 when its +0x2D60 is set); with none, state 1. Then, unless the body's method
// +0x48/+0x80 (obj + 0x44) says yes, func_18F138 (0x18F138)(world, &event). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x131CE0, FaceOther_131CE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t from = frame.at(0), at = frame.at(0x10), event = frame.at(0x50);
    call(rdram, ctx, runtime, 0x126278u, {obj, other});
    const uint32_t vtable = g.ld32(other + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
    const uint32_t method = g.ld32(vtable + 0x24);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {other + delta, from});
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        g.st32(at + i, g.ld32(pos + i));
        g.st32(frame.at(0x20) + i, g.ld32(from + i));
    }
    ctx->f[1] = FPU_SUB_S(g.ldf(at + 0), g.ldf(from + 0));
    ctx->f[2] = FPU_SUB_S(g.ldf(at + 4), g.ldf(from + 4));
    ctx->f[0] = FPU_SUB_S(g.ldf(at + 8), g.ldf(from + 8));
    ctx->f[3] = g.ldf(from + 8);
    ctx->f[4] = g.ldf(from + 4);
    const uint32_t dir = obj + 0x1B60;
    for (const uint32_t to : {frame.at(0x40), frame.at(0x30), dir})
    {
        g.stf(to + 0, ctx->f[1]);
        g.stf(to + 4, ctx->f[2]);
        g.stf(to + 8, ctx->f[0]);
    }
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
    const uint32_t base = other != 0 ? other - 0x44 : 0;
    const uint32_t character = base != 0 ? base - 0x40 : 0;
    const uint32_t world = g.ld32(0x338B2Cu);
    setReg(ctx, 4, character);
    const uint32_t current = world != 0 ? g.ld32(world + 0x6C) : 0;
    if (world != 0)
        setReg(ctx, 6, current);
    if (current == 0)
    {
        g.st32(character + 0x2D80, 1);
        ret(ctx, 1);
        return;
    }
    if (g.ld32(current + 0x50) == 2)
    {
        if (g.ld32(current + 0x54) == 0xA && g.ld32(character + 0x2D60) != 0)
        {
            ctx->f[0] = 0.25f;
            g.stf(character + 0x2D58, ctx->f[0]);
        }
        g.st32(character + 0x2D80, 2);
    }
    const uint32_t body = obj + 0x44;
    const uint32_t vtable2 = g.ld32(body + 0x4);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x80));
    const uint32_t method2 = g.ld32(vtable2 + 0x84);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {body + delta2, body});
    if (reg(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(event, g.ld32(world + 0x6C));
    call(rdram, ctx, runtime, 0x18F138u, {world, event});
    retVoid(ctx);
}
