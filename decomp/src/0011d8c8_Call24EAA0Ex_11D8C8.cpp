// 0x11D8C8 Call24EAA0Ex_11D8C8(obj, p, q): *buf (float) = (obj->+0x40 + 0x10)->+0x30 (float) - obj->+0x148 (float),
// then buf->+4 (float) = (obj->+0x40 + 0x10)->+0x34 (float) - obj->+0x14C (float), then buf->+8 (float) = (obj->+0x40
// + 0x10)->+0x38 (float) - obj->+0x150 (float), then 0x24EAA0(buf), then *p (float) = its float result, then *q
// (float) = obj->+0x110 (float), then f0 (returned) = obj->+0x110 (float); v0 stays what that call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x11D8C8, Call24EAA0Ex_11D8C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const Frame frame(ctx, 0x50); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(obj + 0x40) + 0x10;
    const float t2 = g.ldf(t1 + 0x30);
    const float t3 = g.ldf(obj + 0x148);
    const float t4 = g.ldf(obj + 0x14C);
    const float t5 = FPU_SUB_S(t2, t3);
    const float t6 = g.ldf(obj + 0x150);
    g.stf(frame.at(0), t5);
    const float t7 = g.ldf(t1 + 0x34);
    const float t8 = FPU_SUB_S(t7, t4);
    g.stf(frame.at(4), t8);
    const float t9 = g.ldf(t1 + 0x38);
    const float t10 = FPU_SUB_S(t9, t6);
    g.stf(frame.at(8), t10);
    call(rdram, ctx, runtime, 0x24EAA0u, {frame.at(0)});
    const float fres = ctx->f[0];
    g.stf(p, fres);
    const float t11 = g.ldf(obj + 0x110);
    g.stf(q, t11);
    ctx->f[0] = t11;
    retVoid(ctx);
}
