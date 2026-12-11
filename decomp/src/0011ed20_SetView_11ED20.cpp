// 0x11ED20 SetView_11ED20(obj, f12, f13): the view (*0x33870C)->+0xC gets the angle f12 (degrees):
// f20 = +0xD8 times func_26C590 (0x26C590)(f12 in radians)'s float, then func_17AC68 (0x17AC68)(view, +0xF0..+0xF8,
// up
// (0, 1, 0), f12 = f20); unless f20 and f13 match +0x8C and +0x9C already, +0x8C = f20, +0x90 = +0x98 = the old
// +0x90,
// +0x94 = that call's float, +0x9C = f13 and +0xA0 = 0. Returns obj + 0x8C.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11ED20, SetView_11ED20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t up = frame.at(0), eye = frame.at(0x10), up2 = frame.at(0x20);
    const float second = ctx->f[13];
    const uint32_t view = g.ld32(g.ld32(0x33870Cu) + 0xC);
    ctx->f[12] = FPU_MUL_S(ctx->f[12], asFloat(0x3C8EFA35u)); // pi / 180
    ctx->f[1] = 1.0f;
    g.stf(up + 4, ctx->f[1]);
    g.st32(up, 0);
    g.st32(up + 8, 0);
    call(rdram, ctx, runtime, 0x26C590u, {obj});
    ctx->f[1] = g.ldf(obj + 0xD8);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(eye + i, g.ld32(obj + 0xF0 + i));
    const float scaled = FPU_MUL_S(ctx->f[1], ctx->f[0]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(up2 + i, g.ld32(up + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(up + 4)) << 32 | g.ld32(up)); // a3 / t0: left by the 64-bit copy
    setReg(ctx, 8, g.ld32(up + 8));
    ctx->f[12] = scaled;
    call(rdram, ctx, runtime, 0x17AC68u, {view, eye, up2});
    ctx->f[2] = ctx->f[0];
    const uint32_t cam = obj + 0x8C;
    ctx->f[0] = g.ldf(cam);
    const bool same = setCC(ctx, FPU_C_EQ_S(scaled, ctx->f[0]));
    ctx->f[1] = g.ldf(cam + 4);
    if (same)
    {
        ctx->f[0] = g.ldf(cam + 0x10);
        if (setCC(ctx, FPU_C_EQ_S(second, ctx->f[0])))
        {
            ret(ctx, cam);
            return;
        }
    }
    g.stf(cam, scaled);
    g.stf(cam + 8, ctx->f[2]);
    g.stf(cam + 0xC, ctx->f[1]);
    g.stf(cam + 0x10, second);
    g.st32(cam + 0x14, 0);
    g.stf(cam + 4, ctx->f[1]);
    ret(ctx, cam);
}
