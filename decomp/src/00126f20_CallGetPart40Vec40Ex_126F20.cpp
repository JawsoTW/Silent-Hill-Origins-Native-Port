// 0x126F20 CallGetPart40Vec40Ex_126F20(obj): GetPart40Vec40 (0x13C308)(a0 as it came, buf), then *buf (float) = (*buf
// (float) - *obj (float)), then buf->+4 (float) = (buf->+4 (float) - obj->+4 (float)), then buf->+8 (float) =
// (buf->+8 (float) - obj->+8 (float)), then f0 (returned) = (*buf (float) - *obj (float)) * (*buf (float) - *obj
// (float)) + (buf->+4 (float) - obj->+4 (float)) * (buf->+4 (float) - obj->+4 (float)) + (buf->+8 (float) - obj->+8
// (float)) * (buf->+8 (float) - obj->+8 (float)); v0 stays what that call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x126F20, CallGetPart40Vec40Ex_126F20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const Frame frame(ctx, 0x30); // its stack frame (buffers the callees fill)
    setReg(ctx, 5, frame.at(0));
    call(rdram, ctx, runtime, 0x13C308u);
    const float t1 = g.ldf(frame.at(0));
    const float t2 = g.ldf(obj + 8);
    const float t3 = g.ldf(obj);
    const float t4 = g.ldf(obj + 4);
    const float t5 = g.ldf(frame.at(4));
    const float t6 = FPU_SUB_S(t1, t3);
    const float t7 = g.ldf(frame.at(8));
    const float t8 = FPU_SUB_S(t5, t4);
    const float t9 = FPU_SUB_S(t7, t2);
    g.stf(frame.at(0), t6);
    g.stf(frame.at(4), t8);
    g.stf(frame.at(8), t9);
    const float t10 = FPU_MUL_S(t6, t6);
    const float t11 = FPU_MUL_S(t8, t8);
    const float t12 = FPU_MUL_S(t9, t9);
    const float t13 = FPU_ADD_S(t10, t11);
    const float t14 = FPU_ADD_S(t13, t12);
    ctx->f[0] = t14;
    retVoid(ctx);
}
