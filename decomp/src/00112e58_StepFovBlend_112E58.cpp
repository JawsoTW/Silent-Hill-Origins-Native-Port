// 0x112E58 StepFovBlend_112E58(cam): while a blend runs (+0x9C), the current camera (+0xD8[+8]) gets the field of
// view +0xA4 + (+0xA0 - +0xA4) * t (+0x98) (func_113E48 (0x113E48)(+0x90) first, then func_111B18 (0x111B18)), and
// its
// method +0x34/+0x70 (1) takes a weight eased by (1 - (1 - +0x94)^2) between +0xB4 and 0.5625 * +0xB4 (the other way
// when
// +0xA0 == +0xA8). At t = 1 with +0xA0 == +0xA8 the blend ends (+0x9C = 0) and the method is called again with (0,
// 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x112E58, StepFovBlend_112E58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    if (g.ld32(cam + 0x9C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const bool same = setCC(ctx, FPU_C_EQ_S(g.ldf(cam + 0xA0), g.ldf(cam + 0xA8)));
    call(rdram, ctx, runtime, 0x113E48u, {cam + 0x90});
    const uint32_t views = cam + 0xD8;
    ctx->f[1] = g.ldf(cam + 0xA4);
    ctx->f[0] = g.ldf(cam + 0x98);
    ctx->f[12] = FPU_SUB_S(g.ldf(cam + 0xA0), ctx->f[1]);
    ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
    ctx->f[12] = FPU_ADD_S(ctx->f[12], ctx->f[1]);
    call(rdram, ctx, runtime, 0x111B18u, {g.ld32(views + (g.ld32(cam + 8) << 2))});
    ctx->f[3] = 1.0f;
    ctx->f[0] = g.ldf(cam + 0x94);
    ctx->f[2] = 0.75f;
    ctx->f[12] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
    ctx->f[4] = g.ldf(cam + 0xB4);
    ctx->f[1] = FPU_MUL_S(ctx->f[4], ctx->f[2]);
    ctx->f[0] = FPU_MUL_S(ctx->f[12], ctx->f[12]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    ctx->f[12] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
    if (same)
    {
        ctx->f[0] = FPU_SUB_S(ctx->f[4], ctx->f[1]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[12]);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    }
    else
    {
        ctx->f[0] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[12]);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], ctx->f[4]);
    }
    const uint32_t view = g.ld32(views + (g.ld32(cam + 8) << 2));
    setReg(ctx, 6, view); // a2: the camera, left in a2
    const uint32_t vtable = g.ld32(view + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {view + delta, 1});
    ctx->f[1] = g.ldf(cam + 0x98);
    ctx->f[0] = 1.0f;
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[1], ctx->f[0])))
    {
        retVoid(ctx);
        return;
    }
    if (!same)
    {
        setReg(ctx, 5, 0); // a1: set in the branch's delay slot
        retVoid(ctx);
        return;
    }
    g.st32(cam + 0x9C, 0);
    ctx->f[12] = 0.0f;
    const uint32_t last = g.ld32(views + (g.ld32(cam + 8) << 2));
    setReg(ctx, 6, last); // a2: the camera, left in a2
    const uint32_t vtable2 = g.ld32(last + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x70));
    const uint32_t method2 = g.ld32(vtable2 + 0x74);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {last + delta2, 0});
    retVoid(ctx);
}
